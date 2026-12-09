#include "levels/LevelState.hpp"
#include "Game.hpp"
#include "States/OptionsState.hpp"
#include "Player.hpp"
#include "item/InventoryHud.hpp"
#include "States/LevelResultState.hpp"
#include "States/UpgradeShopState.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <random>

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

    updateLevel(
        deltaTime,
        isPlayerMovementBlocked(),
        getActiveArenaBounds());
    updateWorldCoins(deltaTime);
    updateCoinPickupNotices(deltaTime);
    updateWorldItems(deltaTime);
    processEncounterTriggers();
    updateCamera(deltaTime);
}

void LevelState::handleEvent(sf::Event& event)
{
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

std::string LevelState::getTopWeaponIdExcept(
    const std::string& excludedWeaponId)
{
    return getPlayer()
        .getInventory()
        .getBestWeaponIdExcept(excludedWeaponId);
}

bool LevelState::discardWeaponFromPlayer(const std::string& weaponId)
{
    Player& player = getPlayer();
    std::unique_ptr<Item> removed =
        player.getInventory().removeWeaponById(weaponId);
    if (!removed)
    {
        return false;
    }

    player.selectInventorySlot(player.getSelectedInventorySlot());
    return true;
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
