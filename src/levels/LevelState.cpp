#include "include/levels/LevelState.hpp"
#include "include/Game.hpp"
#include "include/States/OptionsState.hpp"
#include "include/Player.hpp"
#include "include/item/InventoryHud.hpp"
#include "include/States/LevelResultState.hpp"
#include "include/States/UpgradeShopState.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <random>
#include <cctype>
#include <cstdint>
#include <filesystem>

LevelState::LevelState(
    sf::RenderWindow* window,
    Game* game,
    const std::string& backgroundPath,
    Designar::DynArray<LevelEncounter> encounters,
    LevelWorldBounds worldBounds,
    float cameraFollowSpeed)
    : State(window, game),
      encounters(std::move(encounters)),
      encounterStatuses(
          static_cast<int>(this->encounters.size()),
          EncounterStatus::Pending),
      worldBounds(worldBounds),
      cameraView(window->getDefaultView()),
      cameraFollowSpeed(std::max(0.f, cameraFollowSpeed)),
      backgroundSprite(backgroundTexture)
{
    if (!backgroundTexture.loadFromFile(backgroundPath))
    {
        throw std::runtime_error("No se pudo cargar el fondo del nivel: " + backgroundPath);
    }

    backgroundTexture.setSmooth(false);
    const sf::Vector2u textureSize = backgroundTexture.getSize();
    backgroundSprite.setTextureRect(
        sf::IntRect(
            {0, 0},
            {static_cast<int>(textureSize.x), static_cast<int>(textureSize.y)}));

    const sf::Vector2f worldSize(
        worldBounds.maximum.x - worldBounds.minimum.x,
        worldBounds.maximum.y - worldBounds.minimum.y);
    backgroundSprite.setPosition(worldBounds.minimum);
    backgroundSprite.setScale({
        worldSize.x / static_cast<float>(textureSize.x),
        worldSize.y / static_cast<float>(textureSize.y)
    });
}

void LevelState::update(float deltaTime)
{
    if (!playerCoinCountInitialized && game != nullptr)
    {
        getPlayer().setAccumulatedCoins(game->getAccumulatedCoins());
        playerCoinCountInitialized = true;
    }
    if (!playerShopUpgradesApplied && game != nullptr)
    {
        game->applyShopUpgrades(getPlayer());
        playerShopUpgradesApplied = true;
    }
    if (!playerAdminBenefitsApplied)
    {
        if (game != nullptr)
        {
            game->applyAdminBenefits(getPlayer());
        }
        playerAdminBenefitsApplied = true;
    }

    if (game != nullptr)
    {
        game->applyPendingMedkits(getPlayer());
    }

    if (isGemCinematicActive())
    {
        updateGemCinematic(deltaTime);
        updateCamera(deltaTime);
        return;
    }

    if (gemCinematicPhase == GemCinematicPhase::PortalOpen)
    {
        gemPortalAnimTimer += std::min(std::max(0.f, deltaTime), 0.05f);
    }

    updateLevel(
            deltaTime,
            isPlayerMovementBlocked(),
            getActiveArenaBounds());
        updateEraGemFragment(deltaTime);
        updateWorldCoins(deltaTime);
        updateCoinPickupNotices(deltaTime);
        updateWorldItems(deltaTime);
        processEncounterTriggers();
        updateCamera(deltaTime);
    }

void LevelState::handleEvent(sf::Event& event)
{
    if (isGemCinematicActive())
    {
        return;
    }

    if (processLevelCheatEvent(event))
    {
        return;
    }

    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed != nullptr)
    {
        if (keyPressed->code == sf::Keyboard::Key::Escape)
        {
            game->pushState(
                std::make_unique<OptionsState>(window, game, *this));
            return;
        }

        if (getPlayer().selectInventorySlotFromKey(keyPressed->code))
        {
            return;
        }

        if (keyPressed->code == sf::Keyboard::Key::F)
        {
            if (getPlayer().useMedkit())
            {
                onMedkitUsed();
            }
            return;
        }

        if (keyPressed->code == sf::Keyboard::Key::E &&
            isPlayerNearWhitePortal() &&
            !resultShown &&
            game != nullptr)
        {
            resultShown = true;
            const sf::Vector2i screenPos =
                window->mapCoordsToPixel(gemCinematicCenter, cameraView);
            game->startIrisTransition(
                {static_cast<float>(screenPos.x), static_cast<float>(screenPos.y)},
                [g = game]()
                {
                    g->launchFinalBossFromVictory();
                },
                0.55f,
                0.45f);
            return;
        }

        if (keyPressed->code == sf::Keyboard::Key::E && tryPickupWorldItem())
        {
            return;
        }
    }

    handleLevelEvent(event);
}

void LevelState::draw()
{
    window->setView(cameraView);
    window->draw(backgroundSprite);
    drawWorldCoins();
    drawWorldItems();
    drawWorld();
    drawEraGemFragment();
    drawGemCinematicWorld();
    drawCoinPickupNotices();
    drawHealingNotice();
    window->setView(window->getDefaultView());
    drawHud();
    const Player& player = getPlayer();
    drawInventoryHud(
        *window,
        player.getInventory(),
        player.getSelectedInventorySlot());
    drawCoinCounter();
    drawGemCinematicOverlay();
}

void LevelState::applyShopUpgrades()
{
    if (game == nullptr)
    {
        return;
    }

    game->applyShopUpgrades(getPlayer());
    getPlayer().setAccumulatedCoins(game->getAccumulatedCoins());
    playerShopUpgradesApplied = true;
}

Inventory& LevelState::getPlayerInventory()
{
    return getPlayer().getInventory();
}

void LevelState::addWorldCoin(
    const sf::Vector2f& position,
    unsigned int value)
{
    auto coin = std::make_unique<CoinItem>();
    coin->setPosition(position);
    worldCoins.push_back({std::move(coin), value});
}

void LevelState::updateWorldCoins(float deltaTime)
{
    const sf::Vector2f playerPosition = getPlayerPosition();
    for (std::size_t index = 0; index < worldCoins.size();)
    {
        WorldCoinDrop& drop = worldCoins[index];
        CoinItem& coin = *drop.coin;
        coin.tryPickup(playerPosition, GameConfig::Coin::PickupRadius);
        coin.update(deltaTime, playerPosition);

        if (coin.isCollected())
        {
            if (game == nullptr)
            {
                throw std::logic_error(
                    "No se puede registrar una moneda sin una partida activa");
            }

            getPlayer().addCoins(drop.value);
            game->addAccumulatedCoins(drop.value);
            coinPickupNotices.push_back({
                drop.value,
                playerPosition,
                GameConfig::Coin::PickupNoticeDuration
            });
            worldCoins.erase(worldCoins.begin() + index);
        }
        else
        {
            ++index;
        }
    }
}

void LevelState::addEnemyDropRule(
    int chancePercent,
    std::function<std::unique_ptr<Item>()> factory)
{
    if (chancePercent <= 0 || !factory)
    {
        return;
    }

    enemyDropRules.append(EnemyDropRule{chancePercent, std::move(factory)});
}

void LevelState::clearEnemyDropRules()
{
    enemyDropRules.clear();
}

void LevelState::setItemPickupRadius(float radius)
{
    itemPickupRadius = std::max(0.f, radius);
}

void LevelState::addWorldItem(std::unique_ptr<Item> item)
{
    if (item != nullptr)
    {
        worldItems.append(std::move(item));
    }
}

void LevelState::spawnEnemyDrop(const sf::Vector2f& position)
{
    static std::mt19937 rng(std::random_device{}());
    if (!enemyDropRules.is_empty())
    {
        std::uniform_int_distribution<int> rollDist(1, 100);
        const int roll = rollDist(rng);

        int accumulatedChance = 0;
        for (std::size_t index = 0; index < enemyDropRules.size(); ++index)
        {
            const EnemyDropRule& rule = enemyDropRules[index];
            accumulatedChance += rule.chancePercent;
            if (roll <= accumulatedChance)
            {
                if (std::unique_ptr<Item> droppedItem = rule.factory())
                {
                    droppedItem->setPosition(position);
                    worldItems.append(std::move(droppedItem));
                }
                break;
            }
        }
    }

    std::uniform_int_distribution<int> coinRoll(1, 100);
    if (coinRoll(rng) <= GameConfig::Coin::EnemyDropChancePercent)
    {
        std::uniform_int_distribution<unsigned int> coinValue(
            GameConfig::Coin::EnemyDropMinimumValue,
            GameConfig::Coin::EnemyDropMaximumValue);
        addWorldCoin(position, coinValue(rng));
    }
}

bool LevelState::tryPickupWorldItem()
{
    Player& player = getPlayer();
    if (player.isDead() || !player.getInventory().hasSpace())
    {
        return false;
    }

    const sf::Vector2f playerPosition = getPlayerPosition();
    for (std::size_t index = 0; index < worldItems.size(); ++index)
    {
        if (worldItems[index]->tryPickup(playerPosition, itemPickupRadius))
        {
            return true;
        }
    }

    return false;
}

void LevelState::updateWorldItems(float deltaTime)
{
    Player& player = getPlayer();
    const sf::Vector2f playerPosition = getPlayerPosition();

    for (std::size_t index = 0; index < worldItems.size();)
    {
        worldItems[index]->update(deltaTime, playerPosition);
        if (worldItems[index]->isCollected() && player.getInventory().hasSpace())
        {
            if (player.addItem(std::move(worldItems[index])))
            {
                worldItems.remove_pos_closing_breach(index);
                continue;
            }
        }
        ++index;
    }
}

void LevelState::drawWorldItems()
{
    for (std::size_t index = 0; index < worldItems.size(); ++index)
    {
        worldItems[index]->draw(*window);
    }
}

void LevelState::drawWorldCoins()
{
    for (const WorldCoinDrop& drop : worldCoins)
    {
        drop.coin->draw(*window);
    }
}

void LevelState::updateCoinPickupNotices(float deltaTime)
{
    const float dt = std::max(0.f, deltaTime);
    for (std::size_t index = 0; index < coinPickupNotices.size();)
    {
        CoinPickupNotice& notice = coinPickupNotices[index];
        notice.remainingTime -= dt;
        notice.position.y -= GameConfig::Coin::PickupNoticeRiseSpeed * dt;
        if (notice.remainingTime <= 0.f)
        {
            coinPickupNotices.erase(coinPickupNotices.begin() + index);
        }
        else
        {
            ++index;
        }
    }
}

void LevelState::drawCoinPickupNotices()
{
    for (const CoinPickupNotice& notice : coinPickupNotices)
    {
        drawAmountNotice(
            notice.value,
            notice.position,
            sf::Color(255, 222, 112));
    }
}

void LevelState::drawHealingNotice()
{
    const Player& player = getPlayer();
    if (player.getHealNoticeAmount() <= 0 ||
        player.getHealNoticeRemaining() <= 0.f)
    {
        return;
    }

    const float elapsed =
        GameConfig::Medkit::HealNoticeDuration -
        player.getHealNoticeRemaining();
    sf::Vector2f position = player.getHealNoticePosition();
    position.y -= 42.f + elapsed * GameConfig::Medkit::HealNoticeRiseSpeed;
    drawAmountNotice(
        static_cast<std::uint64_t>(player.getHealNoticeAmount()),
        position,
        sf::Color(112, 235, 145));
}

void LevelState::drawAmountNotice(
    std::uint64_t amount,
    const sf::Vector2f& position,
    const sf::Color& color)
{
    static constexpr bool segments[10][7] = {
        {true, true, true, true, true, true, false},
        {false, true, true, false, false, false, false},
        {true, true, false, true, true, false, true},
        {true, true, true, true, false, false, true},
        {false, true, true, false, false, true, true},
        {true, false, true, true, false, true, true},
        {true, false, true, true, true, true, true},
        {true, true, true, false, false, false, false},
        {true, true, true, true, true, true, true},
        {true, true, true, true, false, true, true}
    };
    constexpr float pixel = 2.f;
    const auto drawBlock = [this, &color](const sf::Vector2f& blockPosition,
                                         const sf::Vector2f& size)
    {
        sf::RectangleShape block(size);
        block.setPosition(blockPosition);
        block.setFillColor(color);
        window->draw(block);
    };

    const std::string amountText = std::to_string(amount);
    const float contentWidth =
        8.f + static_cast<float>(amountText.size()) * 14.f;
    const sf::Vector2f panelPosition(
        position.x - contentWidth * pixel * 0.5f,
        position.y - 42.f);
    sf::RectangleShape panel({
        contentWidth * pixel,
        15.f * pixel
    });
    panel.setPosition(panelPosition);
    panel.setFillColor(sf::Color(20, 24, 30, 210));
    panel.setOutlineColor(sf::Color(color.r, color.g, color.b, 230));
    panel.setOutlineThickness(1.f);
    window->draw(panel);

    const float plusX = panelPosition.x + 5.f;
    const float digitY = panelPosition.y + 4.f;
    drawBlock({plusX, panelPosition.y + 12.f}, {6.f, pixel});
    drawBlock({plusX + 2.f, panelPosition.y + 10.f}, {pixel, 6.f});

    float digitX = panelPosition.x + 18.f;
    for (const char digitChar : amountText)
    {
        const bool* enabled = segments[digitChar - '0'];
        if (enabled[0]) drawBlock({digitX + 2.f, digitY}, {7.f, pixel});
        if (enabled[1]) drawBlock({digitX + 9.f, digitY + 2.f}, {pixel, 6.f});
        if (enabled[2]) drawBlock({digitX + 9.f, digitY + 10.f}, {pixel, 6.f});
        if (enabled[3]) drawBlock({digitX + 2.f, digitY + 16.f}, {7.f, pixel});
        if (enabled[4]) drawBlock({digitX, digitY + 10.f}, {pixel, 6.f});
        if (enabled[5]) drawBlock({digitX, digitY + 2.f}, {pixel, 6.f});
        if (enabled[6]) drawBlock({digitX + 2.f, digitY + 8.f}, {7.f, pixel});
        digitX += 14.f;
    }
}

void LevelState::onMedkitUsed()
{
}

void LevelState::drawCoinCounter()
{
    const std::string count =
        std::to_string(getPlayer().getAccumulatedCoins());
    const float panelWidth =
        52.f + static_cast<float>(count.size()) * 14.f;
    const sf::Vector2f panelPosition(20.f, 94.f);

    sf::RectangleShape panel({panelWidth, 40.f});
    panel.setPosition(panelPosition);
    panel.setFillColor(sf::Color(22, 25, 30, 225));
    panel.setOutlineColor(sf::Color(180, 145, 55, 230));
    panel.setOutlineThickness(2.f);
    window->draw(panel);

    sf::CircleShape coinIcon(9.f);
    coinIcon.setOrigin({9.f, 9.f});
    coinIcon.setPosition({
        panelPosition.x + 19.f,
        panelPosition.y + 20.f
    });
    coinIcon.setFillColor(sf::Color(245, 194, 55));
    coinIcon.setOutlineColor(sf::Color(255, 230, 120));
    coinIcon.setOutlineThickness(2.f);
    window->draw(coinIcon);

    static constexpr bool segments[10][7] = {
        {true, true, true, true, true, true, false},
        {false, true, true, false, false, false, false},
        {true, true, false, true, true, false, true},
        {true, true, true, true, false, false, true},
        {false, true, true, false, false, true, true},
        {true, false, true, true, false, true, true},
        {true, false, true, true, true, true, true},
        {true, true, true, false, false, false, false},
        {true, true, true, true, true, true, true},
        {true, true, true, true, false, true, true}
    };
    const auto drawSegment = [this, &panelPosition](
                                 float x,
                                 float y,
                                 float width,
                                 float height)
    {
        sf::RectangleShape segment({width, height});
        segment.setPosition({
            panelPosition.x + x,
            panelPosition.y + y
        });
        segment.setFillColor(sf::Color(255, 226, 115));
        window->draw(segment);
    };

    float digitX = panelPosition.x + 36.f;
    for (const char digitChar : count)
    {
        const int digit = digitChar - '0';
        const bool* enabled = segments[digit];
        if (enabled[0]) drawSegment(digitX + 2.f, 10.f, 7.f, 2.f);
        if (enabled[1]) drawSegment(digitX + 9.f, 12.f, 2.f, 6.f);
        if (enabled[2]) drawSegment(digitX + 9.f, 22.f, 2.f, 6.f);
        if (enabled[3]) drawSegment(digitX + 2.f, 28.f, 7.f, 2.f);
        if (enabled[4]) drawSegment(digitX, 22.f, 2.f, 6.f);
        if (enabled[5]) drawSegment(digitX, 12.f, 2.f, 6.f);
        if (enabled[6]) drawSegment(digitX + 2.f, 20.f, 7.f, 2.f);
        digitX += 14.f;
    }
}

void LevelState::completeEncounter(int encounterIndex)
{
    if (encounterIndex < 0 ||
        encounterIndex >= static_cast<int>(encounterStatuses.size()) ||
        encounterStatuses[encounterIndex] != EncounterStatus::Active)
    {
        return;
    }

    encounterStatuses[encounterIndex] = EncounterStatus::Completed;
}

bool LevelState::areAllEncountersCompleted() const
{
    for (std::size_t index = 0; index < encounterStatuses.size(); ++index)
    {
        if (encounterStatuses[index] != EncounterStatus::Completed)
        {
            return false;
        }
    }

    return true;
}

bool LevelState::completeLevelProgress()
{
    if (levelCompleted || game == nullptr || !game->completeCurrentLevel())
    {
        return false;
    }

    levelCompleted = true;
    return true;
}

void LevelState::triggerVictory()
{
    if (resultShown || game == nullptr)
    {
        return;
    }

    completeLevelProgress();
    resultShown = true;
    game->pushState(
        std::make_shared<LevelResultState>(
            window,
            game,
            *this,
            LevelResultState::Result::Victory));
}

void LevelState::triggerMiniBossVictory()
{
    if (resultShown || game == nullptr ||
        !game->completeCurrentMiniBoss())
    {
        return;
    }

    levelCompleted = true;
    resultShown = true;
    game->pushState(
        std::make_shared<LevelResultState>(
            window,
            game,
            *this,
            LevelResultState::Result::Victory));
}

void LevelState::triggerDefeat()
{
    if (resultShown || game == nullptr)
    {
        return;
    }

    resultShown = true;
    game->pushState(std::make_unique<LevelResultState>(
        window,
        game,
        *this,
        LevelResultState::Result::Defeat));
}

void LevelState::setBackground(
    const std::string& backgroundPath,
    const LevelWorldBounds& newWorldBounds)
{
    if (!backgroundTexture.loadFromFile(backgroundPath))
    {
        throw std::runtime_error(
            "No se pudo cargar el fondo del nivel: " + backgroundPath);
    }

    backgroundTexture.setSmooth(false);
    const sf::Vector2u textureSize = backgroundTexture.getSize();
    backgroundSprite.setTextureRect(sf::IntRect(
        {0, 0},
        {static_cast<int>(textureSize.x), static_cast<int>(textureSize.y)}));

    worldBounds = newWorldBounds;
    const sf::Vector2f worldSize(
        worldBounds.maximum.x - worldBounds.minimum.x,
        worldBounds.maximum.y - worldBounds.minimum.y);
    backgroundSprite.setPosition(worldBounds.minimum);
    backgroundSprite.setScale({
        worldSize.x / static_cast<float>(textureSize.x),
        worldSize.y / static_cast<float>(textureSize.y)
    });

    sf::Vector2f center = getPlayerPosition();
    clampCameraCenter(center);
    cameraView.setCenter(center);
}

bool LevelState::isPlayerMovementBlocked() const
{
    for (std::size_t index = 0; index < encounters.size(); ++index)
    {
        if (encounters[index].type == LevelEncounter::Type::Wave &&
            encounterStatuses[index] == EncounterStatus::Active)
        {
            return true;
        }
    }

    return false;
}

std::optional<LevelArenaBounds> LevelState::getActiveArenaBounds() const
{
    for (std::size_t index = 0; index < encounters.size(); ++index)
    {
        if (encounterStatuses[index] == EncounterStatus::Active &&
            encounters[index].arenaBounds.has_value())
        {
            return encounters[index].arenaBounds;
        }
    }

    return std::nullopt;
}

const sf::View& LevelState::getCameraView() const
{
    return cameraView;
}

void LevelState::processEncounterTriggers()
{
    for (int index = 0; index < static_cast<int>(encounters.size()); ++index)
    {
        if (encounterStatuses[index] != EncounterStatus::Pending ||
            !canActivateEncounter(index))
        {
            continue;
        }

        encounterStatuses[index] = EncounterStatus::Active;
        spawnEncounter(index, encounters[index]);
    }
}

bool LevelState::processLevelCheatEvent(const sf::Event& event)
{
    if (resultShown)
    {
        return false;
    }

    const auto* textEntered = event.getIf<sf::Event::TextEntered>();
    if (textEntered == nullptr || textEntered->unicode >= 128)
    {
        return false;
    }

    const unsigned char raw =
        static_cast<unsigned char>(textEntered->unicode);
    if (!std::isalpha(raw))
    {
        return false;
    }

    constexpr char SelfDefeatCode[] = "YUJAIZA";
    constexpr std::size_t CodeLength = 7;

    levelCheatBuffer.push_back(static_cast<char>(std::toupper(raw)));
    if (levelCheatBuffer.size() > CodeLength)
    {
        levelCheatBuffer.erase(0, levelCheatBuffer.size() - CodeLength);
    }

    if (levelCheatBuffer == SelfDefeatCode)
    {
        levelCheatBuffer.clear();
        Player& player = getPlayer();
        player.Entity::setHp(0);
        player.setHp(0);
        return true;
    }

    return false;
}

bool LevelState::canActivateEncounter(int encounterIndex) const
{
    const LevelEncounter& encounter = encounters[encounterIndex];
    if (encounter.type == LevelEncounter::Type::Wave)
    {
        for (std::size_t index = 0; index < encounterStatuses.size(); ++index)
        {
            if (encounterStatuses[index] == EncounterStatus::Active &&
                encounters[index].type == LevelEncounter::Type::Wave)
            {
                return false;
            }
        }
    }

    if (encounter.trigger == LevelEncounter::Trigger::AtPosition)
    {
        return getPlayerPosition().x >= encounter.triggerX;
    }

    return encounterIndex > 0 &&
           encounterStatuses[encounterIndex - 1] == EncounterStatus::Completed;
}

void LevelState::updateCamera(float deltaTime)
{
    sf::Vector2f center = cameraView.getCenter();
    const sf::Vector2f target = getPlayerPosition();
    const float interpolation = 1.f - std::exp(-cameraFollowSpeed * deltaTime);

    center.x += (target.x - center.x) * interpolation;
    center.y = target.y;
    clampCameraCenter(center);
    cameraView.setCenter(center);
}

void LevelState::clampCameraCenter(sf::Vector2f& center) const
{
    const sf::Vector2f halfView = cameraView.getSize() / 2.f;

    if (worldBounds.maximum.x - worldBounds.minimum.x <= cameraView.getSize().x)
    {
        center.x = (worldBounds.minimum.x + worldBounds.maximum.x) / 2.f;
    }
    else
    {
        center.x = std::clamp(
            center.x,
            worldBounds.minimum.x + halfView.x,
            worldBounds.maximum.x - halfView.x);
    }

    if (worldBounds.maximum.y - worldBounds.minimum.y <= cameraView.getSize().y)
    {
        center.y = (worldBounds.minimum.y + worldBounds.maximum.y) / 2.f;
    }
    else
    {
        center.y = std::clamp(
            center.y,
            worldBounds.minimum.y + halfView.y,
            worldBounds.maximum.y - halfView.y);
    }
}

void LevelState::spawnEraGemFragment(
    LevelEra era,
    const sf::Vector2f& position,
    float pickupRadius,
    std::function<void()> onCollected)
{
    if (eraGemSpawned)
    {
        return;
    }

    ensureGemTexturesLoaded();
    eraGemSpawned = true;
    eraGemCollected = false;
    eraGemEra = era;
    eraGemPosition = position;
    eraGemPickupRadius = std::max(24.f, pickupRadius);
    eraGemPulseTimer = 0.f;
    onEraGemCollected = std::move(onCollected);
}

bool LevelState::hasEraGemFragment() const
{
    return eraGemSpawned;
}

bool LevelState::isGemCinematicActive() const
{
    return gemCinematicPhase != GemCinematicPhase::None &&
           gemCinematicPhase != GemCinematicPhase::PortalOpen;
}

bool LevelState::isWhitePortalOpen() const
{
    return gemCinematicPhase == GemCinematicPhase::PortalOpen;
}

bool LevelState::isPlayerNearWhitePortal() const
{
    if (gemCinematicPhase != GemCinematicPhase::PortalOpen)
    {
        return false;
    }

    const sf::Vector2f diff = getPlayerPosition() - gemPortalGroundPosition;
    constexpr float PortalEnterRadius = 150.f;
    return (diff.x * diff.x + diff.y * diff.y) <=
           PortalEnterRadius * PortalEnterRadius;
}

void LevelState::ensureGemTexturesLoaded()
{
    if (gemTexturesAttempted)
    {
        return;
    }

    gemTexturesAttempted = true;
    if (std::filesystem::exists(GameConfig::Gem::FragmentImagePath) &&
        gemFragmentTexture.loadFromFile(GameConfig::Gem::FragmentImagePath))
    {
        gemFragmentTexture.setSmooth(false);
        gemFragmentTextureLoaded = true;
    }

    if (std::filesystem::exists(GameConfig::Gem::CompleteImagePath) &&
        gemCompleteTexture.loadFromFile(GameConfig::Gem::CompleteImagePath))
    {
        gemCompleteTexture.setSmooth(false);
        gemCompleteTextureLoaded = true;
    }
}

void LevelState::updateEraGemFragment(float deltaTime)
{
    if (!eraGemSpawned || eraGemCollected || resultShown || game == nullptr)
    {
        return;
    }

    eraGemPulseTimer += std::max(0.f, deltaTime);

    // Espera 0.90 s mientras baja el fragmento con el haz de luz para que siempre se vea
    constexpr float RevealDuration = 0.90f;
    if (eraGemPulseTimer < RevealDuration)
    {
        return;
    }

    const sf::Vector2f diff = getPlayerPosition() - eraGemPosition;
    const float distSq = diff.x * diff.x + diff.y * diff.y;
    if (distSq > eraGemPickupRadius * eraGemPickupRadius)
    {
        return;
    }

    eraGemCollected = true;
    if (onEraGemCollected)
    {
        auto callback = std::move(onEraGemCollected);
        onEraGemCollected = nullptr;
        callback();
    }

    const bool allThreeCollected = game->collectGemFragment(eraGemEra);
    gemCollectedCountForBanner = game->getCollectedGemFragmentCount();
    levelCompleted = true;

    const sf::Vector2f playerPos = getPlayerPosition();
    const float halfViewX = cameraView.getSize().x * 0.5f;
    const float clampedX = std::clamp(
        playerPos.x,
        worldBounds.minimum.x + std::min(halfViewX * 0.45f, 220.f),
        worldBounds.maximum.x - std::min(halfViewX * 0.45f, 220.f));
    gemPortalGroundPosition = {clampedX, playerPos.y};
    gemCinematicCenter = {clampedX, playerPos.y - 120.f};

    gemCinematicTimer = 0.f;
    gemPortalAnimTimer = 0.f;
    gemFlashAlpha = 0.f;

    if (!allThreeCollected)
    {
        // Cinematica de fragmento obtenido (1/3 o 2/3) antes de la ventana de victoria
        gemCinematicPhase = GemCinematicPhase::FragmentAcquired;
        return;
    }

    // Se reunieron los 3 fragmentos: iniciar cinematica de union y portal blanco
    gemCinematicPhase = GemCinematicPhase::Orbiting;
}

void LevelState::updateGemCinematic(float deltaTime)
{
    const float dt = std::min(std::max(0.f, deltaTime), 0.05f);
    gemCinematicTimer += dt;
    gemPortalAnimTimer += dt;

    if (gemCinematicPhase == GemCinematicPhase::FragmentAcquired)
    {
        // Destello suave al capturar el fragmento
        if (gemCinematicTimer <= 0.25f)
        {
            gemFlashAlpha = (gemCinematicTimer / 0.25f) * 170.f;
        }
        else if (gemCinematicTimer <= 0.75f)
        {
            gemFlashAlpha = (1.f - (gemCinematicTimer - 0.25f) / 0.50f) * 170.f;
        }
        else
        {
            gemFlashAlpha = 0.f;
        }

        if (gemCinematicTimer >= 2.10f)
        {
            gemCinematicPhase = GemCinematicPhase::None;
            gemCinematicTimer = 0.f;
            gemFlashAlpha = 0.f;

            if (!resultShown && game != nullptr)
            {
                resultShown = true;
                game->pushState(
                    std::make_shared<LevelResultState>(
                        window,
                        game,
                        *this,
                        LevelResultState::Result::Victory));
            }
        }
        return;
    }

    if (gemCinematicPhase == GemCinematicPhase::Orbiting)
    {
        if (gemCinematicTimer >= 1.75f)
        {
            gemCinematicPhase = GemCinematicPhase::Merging;
            gemCinematicTimer = 0.f;
        }
        return;
    }

    if (gemCinematicPhase == GemCinematicPhase::Merging)
    {
        const float t = std::clamp(gemCinematicTimer / 0.80f, 0.f, 1.f);
        gemFlashAlpha = t > 0.60f
            ? ((t - 0.60f) / 0.40f) * 255.f
            : 0.f;

        if (gemCinematicTimer >= 0.80f)
        {
            gemCinematicPhase = GemCinematicPhase::WhiteFlash;
            gemCinematicTimer = 0.f;
            gemFlashAlpha = 255.f;
        }
        return;
    }

    if (gemCinematicPhase == GemCinematicPhase::WhiteFlash)
    {
        if (gemCinematicTimer <= 0.30f)
        {
            gemFlashAlpha = 255.f;
        }
        else
        {
            const float fadeT = std::clamp(
                (gemCinematicTimer - 0.30f) / 0.85f, 0.f, 1.f);
            gemFlashAlpha = (1.f - fadeT) * 255.f;
        }

        if (gemCinematicTimer >= 1.15f)
        {
            gemCinematicPhase = GemCinematicPhase::PortalOpen;
            gemCinematicTimer = 0.f;
            gemFlashAlpha = 0.f;
        }
    }
}
void LevelState::drawEraGemFragment()
{
    if (!eraGemSpawned || eraGemCollected)
    {
        return;
    }

    constexpr float RevealDuration = 0.90f;
    const float revealT = std::clamp(eraGemPulseTimer / RevealDuration, 0.f, 1.f);
    const float inv = 1.f - revealT;
    const float dropOffset = inv * inv * 190.f;
    const float bobY = revealT >= 1.f
        ? std::sin((eraGemPulseTimer - RevealDuration) * 4.2f) * 10.f
        : 0.f;
    const sf::Vector2f drawPos{
        eraGemPosition.x,
        eraGemPosition.y - 54.f - dropOffset + bobY
    };

    sf::Color auraColor(140, 215, 255);
    if (eraGemEra == LevelEra::Past)
    {
        auraColor = sf::Color(175, 110, 255);
    }
    else if (eraGemEra == LevelEra::Present)
    {
        auraColor = sf::Color(255, 205, 95);
    }
    else if (eraGemEra == LevelEra::Future)
    {
        auraColor = sf::Color(95, 235, 255);
    }

    // Haz de luz vertical mientras aparece la gema (y tenue despues para guiar al jugador)
    const float beamWidth = revealT < 1.f ? (64.f - 32.f * revealT) : 28.f;
    const auto beamAlpha = static_cast<std::uint8_t>(
        revealT < 1.f ? (155.f - 85.f * revealT) : 48.f);
    sf::RectangleShape beam({beamWidth, 950.f});
    beam.setOrigin({beamWidth * 0.5f, 950.f});
    beam.setPosition(eraGemPosition);
    beam.setFillColor(sf::Color(auraColor.r, auraColor.g, auraColor.b, beamAlpha));
    window->draw(beam);

    // Halo en el suelo para ubicar facilmente el fragmento
    const float groundR = 36.f + 6.f * std::sin(eraGemPulseTimer * 5.f);
    sf::CircleShape groundRing(groundR);
    groundRing.setOrigin({groundR, groundR});
    groundRing.setScale({1.f, 0.35f});
    groundRing.setPosition(eraGemPosition);
    groundRing.setFillColor(sf::Color(auraColor.r, auraColor.g, auraColor.b, 90));
    groundRing.setOutlineThickness(2.5f);
    groundRing.setOutlineColor(sf::Color(255, 255, 255, 220));
    window->draw(groundRing);

    const float pulse = 1.f + 0.08f * std::sin(eraGemPulseTimer * 5.f);
    drawGemFragmentVisual(drawPos, pulse, auraColor, std::sin(eraGemPulseTimer * 2.5f) * 8.f);

    for (int i = 0; i < 4; ++i)
    {
        const float angle = eraGemPulseTimer * 2.4f + static_cast<float>(i) * 1.5708f;
        sf::CircleShape sparkle(3.5f);
        sparkle.setOrigin({3.5f, 3.5f});
        sparkle.setPosition({
            drawPos.x + std::cos(angle) * 34.f,
            drawPos.y + std::sin(angle) * 38.f
        });
        sparkle.setFillColor(sf::Color(255, 255, 255, 235));
        window->draw(sparkle);
    }
}

void LevelState::drawGemCinematicWorld()
{
    if (gemCinematicPhase == GemCinematicPhase::None)
    {
        return;
    }

    if (gemCinematicPhase == GemCinematicPhase::FragmentAcquired)
    {
        const float t = std::clamp(gemCinematicTimer / 2.10f, 0.f, 1.f);
        const float rise = std::min(1.f, t * 2.2f);
        const sf::Vector2f fragPos{
            gemCinematicCenter.x,
            gemCinematicCenter.y + 42.f * (1.f - rise) - std::sin(t * 8.f) * 5.f
        };

        sf::Color auraColor(140, 215, 255);
        if (eraGemEra == LevelEra::Past)
        {
            auraColor = sf::Color(185, 115, 255);
        }
        else if (eraGemEra == LevelEra::Present)
        {
            auraColor = sf::Color(255, 210, 95);
        }
        else if (eraGemEra == LevelEra::Future)
        {
            auraColor = sf::Color(95, 235, 255);
        }

        // Rayos de luz girando detras del fragmento obtenido
        for (int i = 0; i < 8; ++i)
        {
            const float deg = gemCinematicTimer * 75.f + static_cast<float>(i) * 45.f;
            const float len = 110.f + 55.f * rise;
            sf::RectangleShape ray({8.f, len});
            ray.setOrigin({4.f, len * 0.5f});
            ray.setPosition(fragPos);
            ray.setRotation(sf::degrees(deg));
            ray.setFillColor(sf::Color(255, 255, 255, 130));
            window->draw(ray);
        }

        // Anillo expansivo al recogerlo
        const float waveP = std::fmod(gemCinematicTimer * 0.9f, 1.f);
        const float waveR = 32.f + waveP * 115.f;
        sf::CircleShape ring(waveR, 40);
        ring.setOrigin({waveR, waveR});
        ring.setPosition(fragPos);
        ring.setFillColor(sf::Color::Transparent);
        ring.setOutlineThickness(3.f);
        ring.setOutlineColor(sf::Color(
            auraColor.r, auraColor.g, auraColor.b,
            static_cast<std::uint8_t>((1.f - waveP) * 220.f)));
        window->draw(ring);

        drawGemFragmentVisual(
            fragPos,
            1.25f + 0.15f * std::sin(gemCinematicTimer * 7.f),
            auraColor,
            std::sin(gemCinematicTimer * 4.f) * 12.f);
        return;
    }

    if (gemCinematicPhase == GemCinematicPhase::Orbiting)
    {
        const float t = std::clamp(gemCinematicTimer / 1.75f, 0.f, 1.f);
        const float eased = t * t;
        const float orbitRadius = (1.f - eased) * 145.f + 10.f;
        const float spinAngle = t * t * 13.5f;

        const float coreR = 18.f + t * 52.f;
        sf::CircleShape glow(coreR);
        glow.setOrigin({coreR, coreR});
        glow.setPosition(gemCinematicCenter);
        glow.setFillColor(sf::Color(
            240, 250, 255, static_cast<std::uint8_t>(45.f + t * 155.f)));
        window->draw(glow);

        const sf::Color eraColors[3] = {
            sf::Color(185, 120, 255),
            sf::Color(255, 215, 110),
            sf::Color(115, 240, 255)
        };

        for (int i = 0; i < 3; ++i)
        {
            const float angle = spinAngle + static_cast<float>(i) * 2.094395f;
            const sf::Vector2f fragPos{
                gemCinematicCenter.x + std::cos(angle) * orbitRadius,
                gemCinematicCenter.y + std::sin(angle) * (orbitRadius * 0.72f)
            };
            drawGemFragmentVisual(
                fragPos,
                1.05f + 0.2f * t,
                eraColors[i],
                angle * 45.f);
        }
        return;
    }

    if (gemCinematicPhase == GemCinematicPhase::Merging)
    {
        const float t = std::clamp(gemCinematicTimer / 0.80f, 0.f, 1.f);
        const float scaleMult = 0.85f + 0.65f * t;
        drawCompleteGemVisual(gemCinematicCenter, scaleMult, t);
        return;
    }

    // WhiteFlash y PortalOpen: portal blanco deslumbrante abierto en el escenario
    const float openFactor = gemCinematicPhase == GemCinematicPhase::WhiteFlash
        ? std::clamp(gemCinematicTimer / 0.35f, 0.4f, 1.f)
        : 1.f;
    drawWhitePortal(gemCinematicCenter, openFactor, gemPortalAnimTimer);

    if (gemCinematicPhase == GemCinematicPhase::PortalOpen)
    {
        const bool nearPortal = isPlayerNearWhitePortal();
        const float floatY = std::sin(gemPortalAnimTimer * 5.f) * 5.f;
        const sf::Vector2f promptPos{
            gemCinematicCenter.x,
            gemCinematicCenter.y - 165.f + floatY
        };

        sf::RectangleShape badge({nearPortal ? 310.f : 230.f, 34.f});
        badge.setOrigin({badge.getSize().x * 0.5f, badge.getSize().y * 0.5f});
        badge.setPosition(promptPos);
        badge.setFillColor(sf::Color(12, 16, 28, nearPortal ? 230 : 175));
        badge.setOutlineThickness(2.f);
        badge.setOutlineColor(nearPortal
            ? sf::Color(255, 245, 170)
            : sf::Color(195, 230, 255, 190));
        window->draw(badge);

        drawGemBannerText(
            nearPortal ? "PRESIONA E ENTRAR" : "PORTAL FINAL",
            promptPos,
            2.2f,
            nearPortal ? sf::Color(255, 248, 195) : sf::Color(225, 244, 255));
    }
}

void LevelState::drawGemCinematicOverlay()
{
    const sf::Vector2u winSize = window->getSize();
    const float w = static_cast<float>(winSize.x);
    const float h = static_cast<float>(winSize.y);

    if (isGemCinematicActive())
    {
        const float barH = std::min(58.f, h * 0.065f);
        sf::RectangleShape topBar({w, barH});
        topBar.setPosition({0.f, 0.f});
        topBar.setFillColor(sf::Color(8, 10, 18, 220));
        window->draw(topBar);

        sf::RectangleShape bottomBar({w, barH});
        bottomBar.setPosition({0.f, h - barH});
        bottomBar.setFillColor(sf::Color(8, 10, 18, 220));
        window->draw(bottomBar);

        if (gemCinematicPhase == GemCinematicPhase::FragmentAcquired)
        {
            const std::string label =
                "FRAGMENTO OBTENIDO  " +
                std::to_string(gemCollectedCountForBanner) + "/3";
            sf::RectangleShape banner({560.f, 52.f});
            banner.setOrigin({280.f, 26.f});
            banner.setPosition({w * 0.5f, h * 0.18f});
            banner.setFillColor(sf::Color(14, 18, 30, 225));
            banner.setOutlineThickness(2.5f);
            banner.setOutlineColor(sf::Color(185, 225, 255));
            window->draw(banner);

            drawGemBannerText(label, {w * 0.5f, h * 0.18f}, 3.0f, sf::Color(245, 250, 255));
        }
        else if (gemCinematicPhase == GemCinematicPhase::Orbiting ||
                 gemCinematicPhase == GemCinematicPhase::Merging)
        {
            drawGemBannerText(
                "LOS 3 FRAGMENTOS SE UNEN",
                {w * 0.5f, h * 0.16f},
                3.1f,
                sf::Color(255, 248, 215));
        }
    }

    if (gemFlashAlpha <= 0.5f)
    {
        return;
    }

    sf::RectangleShape flash({w, h});
    flash.setFillColor(sf::Color(
        255,
        255,
        255,
        static_cast<std::uint8_t>(std::clamp(gemFlashAlpha, 0.f, 255.f))));
    window->draw(flash);
}

void LevelState::drawGemBannerText(
    const std::string& text,
    const sf::Vector2f& center,
    float pixelSize,
    const sf::Color& color)
{
    auto getGlyph = [](char rawChar) -> const std::uint8_t*
    {
        const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(rawChar)));
        static constexpr std::uint8_t D1[7] = {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E};
        static constexpr std::uint8_t D2[7] = {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F};
        static constexpr std::uint8_t D3[7] = {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E};
        static constexpr std::uint8_t A[7] = {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
        static constexpr std::uint8_t B[7] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
        static constexpr std::uint8_t D[7] = {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
        static constexpr std::uint8_t E[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
        static constexpr std::uint8_t F[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
        static constexpr std::uint8_t G[7] = {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0E};
        static constexpr std::uint8_t I[7] = {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
        static constexpr std::uint8_t L[7] = {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F};
        static constexpr std::uint8_t M[7] = {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11};
        static constexpr std::uint8_t N[7] = {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11};
        static constexpr std::uint8_t O[7] = {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
        static constexpr std::uint8_t P[7] = {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10};
        static constexpr std::uint8_t R[7] = {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11};
        static constexpr std::uint8_t S[7] = {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E};
        static constexpr std::uint8_t T[7] = {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
        static constexpr std::uint8_t U[7] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
        static constexpr std::uint8_t SLASH[7] = {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10};
        static constexpr std::uint8_t SPACE[7] = {0, 0, 0, 0, 0, 0, 0};

        switch (c)
        {
            case '1': return D1; case '2': return D2; case '3': return D3;
            case 'A': return A; case 'B': return B; case 'D': return D;
            case 'E': return E; case 'F': return F; case 'G': return G;
            case 'I': return I; case 'L': return L; case 'M': return M;
            case 'N': return N; case 'O': return O; case 'P': return P;
            case 'R': return R; case 'S': return S; case 'T': return T; 
            case 'U': return U; case '/': return SLASH;
            default: return SPACE;
        }
    };

    if (text.empty())
    {
        return;
    }

    const float charAdvance = 6.f * pixelSize;
    const float totalWidth = static_cast<float>(text.size()) * charAdvance - pixelSize;
    const float totalHeight = 7.f * pixelSize;
    const float startX = center.x - totalWidth * 0.5f;
    const float startY = center.y - totalHeight * 0.5f;

    sf::RectangleShape px({pixelSize, pixelSize});
    px.setFillColor(color);

    for (std::size_t i = 0; i < text.size(); ++i)
    {
        const std::uint8_t* glyph = getGlyph(text[i]);
        const float charX = startX + static_cast<float>(i) * charAdvance;
        for (int row = 0; row < 7; ++row)
        {
            for (int col = 0; col < 5; ++col)
            {
                if ((glyph[row] & (1 << (4 - col))) != 0)
                {
                    px.setPosition({
                        charX + static_cast<float>(col) * pixelSize,
                        startY + static_cast<float>(row) * pixelSize
                    });
                    window->draw(px);
                }
            }
        }
    }
}

void LevelState::drawGemFragmentVisual(
    const sf::Vector2f& position,
    float scaleMultiplier,
    const sf::Color& auraColor,
    float rotationDeg)
{
    const float auraR = GameConfig::Gem::FragmentVisualSize * 0.68f * scaleMultiplier;
    sf::CircleShape aura(auraR);
    aura.setOrigin({auraR, auraR});
    aura.setPosition(position);
    aura.setFillColor(sf::Color(auraColor.r, auraColor.g, auraColor.b, 95));
    window->draw(aura);

    if (gemFragmentTextureLoaded)
    {
        sf::Sprite sprite(gemFragmentTexture);
        const sf::Vector2u texSize = gemFragmentTexture.getSize();
        const float maxDim = static_cast<float>(std::max(1u, std::max(texSize.x, texSize.y)));
        const float s = (GameConfig::Gem::FragmentVisualSize / maxDim) * scaleMultiplier;
        sprite.setOrigin({
            static_cast<float>(texSize.x) * 0.5f,
            static_cast<float>(texSize.y) * 0.5f
        });
        sprite.setScale({s, s});
        sprite.setRotation(sf::degrees(rotationDeg));
        sprite.setPosition(position);
        window->draw(sprite);
        return;
    }

    // Respaldo geometrico hasta que agregues assets/gema_fragmento.png
    const float sz = 24.f * scaleMultiplier;
    sf::ConvexShape shard(5);
    shard.setPoint(0, {0.f, -sz});
    shard.setPoint(1, {sz * 0.62f, -sz * 0.15f});
    shard.setPoint(2, {sz * 0.35f, sz * 0.85f});
    shard.setPoint(3, {-sz * 0.30f, sz * 0.65f});
    shard.setPoint(4, {-sz * 0.55f, -sz * 0.25f});
    shard.setPosition(position);
    shard.setRotation(sf::degrees(rotationDeg));
    shard.setFillColor(sf::Color(auraColor.r, auraColor.g, auraColor.b, 240));
    shard.setOutlineThickness(2.5f);
    shard.setOutlineColor(sf::Color(245, 252, 255));
    window->draw(shard);
}

void LevelState::drawCompleteGemVisual(
    const sf::Vector2f& position,
    float scaleMultiplier,
    float pulse)
{
    // Rayos de luz blanca irradiando desde la gema completa
    for (int i = 0; i < 8; ++i)
    {
        const float deg = pulse * 120.f + static_cast<float>(i) * 45.f;
        const float len = (95.f + 120.f * pulse) * scaleMultiplier;
        sf::RectangleShape ray({10.f + 8.f * pulse, len});
        ray.setOrigin({ray.getSize().x * 0.5f, len * 0.5f});
        ray.setPosition(position);
        ray.setRotation(sf::degrees(deg));
        ray.setFillColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(120.f + 115.f * pulse)));
        window->draw(ray);
    }

    const float haloR = GameConfig::Gem::CompleteVisualSize * (0.75f + 0.55f * pulse) * scaleMultiplier;
    sf::CircleShape halo(haloR);
    halo.setOrigin({haloR, haloR});
    halo.setPosition(position);
    halo.setFillColor(sf::Color(245, 252, 255, 195));
    window->draw(halo);

    if (gemCompleteTextureLoaded)
    {
        sf::Sprite sprite(gemCompleteTexture);
        const sf::Vector2u texSize = gemCompleteTexture.getSize();
        const float maxDim = static_cast<float>(std::max(1u, std::max(texSize.x, texSize.y)));
        const float s = (GameConfig::Gem::CompleteVisualSize / maxDim) * scaleMultiplier;
        sprite.setOrigin({
            static_cast<float>(texSize.x) * 0.5f,
            static_cast<float>(texSize.y) * 0.5f
        });
        sprite.setScale({s, s});
        sprite.setPosition(position);
        window->draw(sprite);
        return;
    }

    // Respaldo geometrico hasta que agregues assets/gema_completa.png
    const float sz = 42.f * scaleMultiplier;
    sf::ConvexShape gem(6);
    gem.setPoint(0, {0.f, -sz});
    gem.setPoint(1, {sz * 0.72f, -sz * 0.25f});
    gem.setPoint(2, {sz * 0.58f, sz * 0.52f});
    gem.setPoint(3, {0.f, sz});
    gem.setPoint(4, {-sz * 0.58f, sz * 0.52f});
    gem.setPoint(5, {-sz * 0.72f, -sz * 0.25f});
    gem.setPosition(position);
    gem.setFillColor(sf::Color(245, 252, 255));
    gem.setOutlineThickness(4.f);
    gem.setOutlineColor(sf::Color(165, 235, 255));
    window->draw(gem);
}

void LevelState::drawWhitePortal(
    const sf::Vector2f& center,
    float openFactor,
    float time)
{
    const float pulse = 1.f + 0.06f * std::sin(time * 9.f);
    const float baseR = 92.f * openFactor * pulse;

    // Resplandor atmosferico amplio
    const float bloomR = baseR * 1.95f;
    sf::CircleShape bloom(bloomR, 48);
    bloom.setOrigin({bloomR, bloomR});
    bloom.setScale({0.85f, 1.38f});
    bloom.setPosition(center);
    bloom.setFillColor(sf::Color(225, 246, 255, 92));
    window->draw(bloom);

    // Rayos de luz giratorios detras del portal
    for (int i = 0; i < 12; ++i)
    {
        const float angle = time * 42.f + static_cast<float>(i) * 30.f;
        const float rayLen = baseR * (2.5f + 0.35f * std::sin(time * 6.f + static_cast<float>(i)));
        sf::RectangleShape ray({7.f, rayLen});
        ray.setOrigin({3.5f, rayLen * 0.5f});
        ray.setPosition(center);
        ray.setRotation(sf::degrees(angle));
        ray.setFillColor(sf::Color(255, 255, 255, 115));
        window->draw(ray);
    }

    // Anillos blancos en expansion
    for (int ring = 0; ring < 2; ++ring)
    {
        const float phase = std::fmod(time * 0.85f + static_cast<float>(ring) * 0.5f, 1.f);
        const float rr = baseR * (0.95f + phase * 0.90f);
        sf::CircleShape wave(rr, 48);
        wave.setOrigin({rr, rr});
        wave.setScale({0.72f, 1.36f});
        wave.setPosition(center);
        wave.setFillColor(sf::Color::Transparent);
        wave.setOutlineThickness(3.5f * (1.f - phase) + 1.f);
        wave.setOutlineColor(sf::Color(
            255, 255, 255, static_cast<std::uint8_t>((1.f - phase) * 210.f)));
        window->draw(wave);
    }

    // Halo exterior brillante
    const float outerR = baseR * 1.15f;
    sf::CircleShape outer(outerR, 48);
    outer.setOrigin({outerR, outerR});
    outer.setScale({0.70f, 1.38f});
    outer.setPosition(center);
    outer.setFillColor(sf::Color(232, 248, 255, 230));
    outer.setOutlineThickness(5.f);
    outer.setOutlineColor(sf::Color(255, 255, 255, 255));
    window->draw(outer);

    // Nucleo blanco puro deslumbrante
    const float coreR = baseR * 0.88f;
    sf::CircleShape core(coreR, 48);
    core.setOrigin({coreR, coreR});
    core.setScale({0.66f, 1.32f});
    core.setPosition(center);
    core.setFillColor(sf::Color(255, 255, 255, 255));
    window->draw(core);

    // Chispas blancas flotando alrededor del portal
    for (int s = 0; s < 10; ++s)
    {
        const float a = time * 2.2f + static_cast<float>(s) * 0.6283f;
        const float rad = baseR * (1.15f + 0.25f * std::sin(time * 4.f + static_cast<float>(s)));
        sf::CircleShape spark(4.f);
        spark.setOrigin({4.f, 4.f});
        spark.setPosition({
            center.x + std::cos(a) * rad * 0.85f,
            center.y + std::sin(a) * rad * 1.35f
        });
        spark.setFillColor(sf::Color(255, 255, 255, 240));
        window->draw(spark);
    }
}
