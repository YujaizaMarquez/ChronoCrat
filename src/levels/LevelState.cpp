#include "include/levels/LevelState.hpp"
#include "include/Game.hpp"
#include "include/States/OptionsState.hpp"
#include "include/Player.hpp"
#include "include/item/InventoryHud.hpp"
#include "include/States/LevelResultState.hpp"
#include "include/States/UpgradeShopState.hpp"
#include <stdexcept>
#include <utility>
#include <cctype>
#include <cstdint>

LevelState::LevelState(
    sf::RenderWindow* window,
    Game* game,
    const std::string& backgroundPath,
    Designar::DynArray<LevelEncounter> encounters,
    LevelWorldBounds worldBounds,
    float cameraFollowSpeed)
    : State(window, game),
      levelEncounterSystem(std::move(encounters)),
      levelSceneSystem(
          window,
          backgroundPath,
          worldBounds,
          cameraFollowSpeed)
{}

void LevelState::update(float deltaTime)
{
    if (!playerHitSoundConfigured)
    {
        getPlayer().setEntityHitCallback(
            [this]()
            {
                playSoundEffect("damage");
            });
        playerHitSoundConfigured = true;
    }

    if (!playerCoinCountInitialized && game != nullptr)
    {
        getPlayer().setAccumulatedCoins(
            game->getShopSystem().getAccumulatedCoins());
        playerCoinCountInitialized = true;
    }
    if (!playerShopUpgradesApplied && game != nullptr)
    {
        game->getShopSystem().applyUpgrades(
            getPlayer(),
            game->getLastPlayedEra(),
            game->getLastPlayedLevelNumber());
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
        game->getShopSystem().applyPendingMedkits(getPlayer());
    }

    if (eraGemCinematicSystem.isCinematicActive())
    {
        const EraGemCinematicSystem::Event event =
            eraGemCinematicSystem.updateCinematic(deltaTime);
        if (event ==
                EraGemCinematicSystem::Event::FragmentVictoryReady &&
            !resultShown &&
            game != nullptr)
        {
            resultShown = true;
            game->pushState(
                std::make_shared<LevelResultState>(
                    window,
                    game,
                    *this,
                    LevelResultState::Result::Victory));
        }
        levelSceneSystem.updateCamera(deltaTime, getPlayerPosition());
        return;
    }

    eraGemCinematicSystem.updatePortalAnimation(deltaTime);

    const int previousPlayerHealth = getPlayer().getHp();
    playerDamageFlashColor = sf::Color(220, 30, 30);
    updateLevel(
        deltaTime,
        isPlayerMovementBlocked(),
        getActiveArenaBounds());
    playerDamageFlash.update(
        deltaTime,
        previousPlayerHealth,
        getPlayer().getHp(),
        playerDamageFlashColor);
    if (game != nullptr &&
        !resultShown &&
        eraGemCinematicSystem.updateFragment(
            deltaTime,
            getPlayerPosition()))
    {
        const bool allThreeCollected =
            game->collectGemFragment(eraGemCinematicSystem.getFragmentEra());
        const int collectedCount = game->getCollectedGemFragmentCount();
        const LevelWorldBounds& worldBounds =
            levelSceneSystem.getWorldBounds();
        const sf::FloatRect gemWorldBounds(
            worldBounds.minimum,
            worldBounds.maximum - worldBounds.minimum);
        eraGemCinematicSystem.beginCollectionCinematic(
            allThreeCollected,
            collectedCount,
            getPlayerPosition(),
            levelSceneSystem.getCameraView().getSize(),
            gemWorldBounds);
        levelCompleted = true;
    }
    levelRewardSystem.updateWorldCoins(
        deltaTime,
        getPlayerPosition(),
        [this](std::uint64_t value)
        {
            if (game == nullptr)
            {
                throw std::logic_error(
                    "No se puede registrar una moneda sin una partida activa");
            }

            playSoundEffect("coin");
            getPlayer().addCoins(value);
            game->getShopSystem().addAccumulatedCoins(value);
        });
    levelRewardSystem.updateCoinPickupNotices(deltaTime);
    worldItemManager.update(deltaTime, getPlayer(), getPlayerPosition());
    levelEncounterSystem.processTriggers(
        getPlayerPosition().x,
        [this](int encounterIndex, const LevelEncounter& encounter)
        {
            spawnEncounter(encounterIndex, encounter);
        });
    levelSceneSystem.updateCamera(deltaTime, getPlayerPosition());
}

void LevelState::handleEvent(sf::Event& event)
{
    if (eraGemCinematicSystem.isCinematicActive())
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
            playSoundEffect("pausa");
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
                playSoundEffect("medkit");
            }
            return;
        }

        if (keyPressed->code == sf::Keyboard::Key::E &&
            eraGemCinematicSystem.isPlayerNearPortal(getPlayerPosition()) &&
            !resultShown &&
            game != nullptr)
        {
            resultShown = true;
            const sf::Vector2i screenPos =
                window->mapCoordsToPixel(
                    eraGemCinematicSystem.getPortalCenter(),
                    levelSceneSystem.getCameraView());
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

        if (keyPressed->code == sf::Keyboard::Key::E &&
            worldItemManager.tryPickup(getPlayer(), getPlayerPosition()))
        {
            return;
        }
    }

    handleLevelEvent(event);
}

void LevelState::draw()
{
    const EraGemRenderState gemRenderState =
        eraGemCinematicSystem.getRenderState();

    window->setView(levelSceneSystem.getCameraView());
    levelSceneSystem.drawBackground(*window);
    levelRewardSystem.drawWorldCoins(*window);
    worldItemManager.draw(*window);
    drawWorld();
    eraGemRenderer.drawFragment(*window, gemRenderState);
    eraGemCinematicRenderer.drawWorld(
        *window,
        gemRenderState,
        eraGemCinematicSystem.isPlayerNearPortal(getPlayerPosition()),
        eraGemRenderer);
    levelRewardSystem.drawCoinPickupNotices(*window, levelHudRenderer);
    drawHealingNotice();
    window->setView(window->getDefaultView());
    drawHud();
    playerDamageFlash.draw(*window);
    const Player& player = getPlayer();
    drawInventoryHud(
        *window,
        player.getInventory(),
        player.getSelectedInventorySlot());
    levelHudRenderer.drawCoinCounter(
        *window,
        getPlayer().getAccumulatedCoins());
    eraGemCinematicRenderer.drawOverlay(*window, gemRenderState);
}

void LevelState::applyShopUpgrades()
{
    if (game == nullptr)
    {
        return;
    }

    game->getShopSystem().applyUpgrades(
        getPlayer(),
        game->getLastPlayedEra(),
        game->getLastPlayedLevelNumber());
    getPlayer().setAccumulatedCoins(
        game->getShopSystem().getAccumulatedCoins());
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
    levelRewardSystem.addWorldCoin(position, value);
}

void LevelState::addEnemyDropRule(
    int chancePercent,
    std::function<std::unique_ptr<Item>()> factory)
{
    levelRewardSystem.addEnemyDropRule(chancePercent, std::move(factory));
}

void LevelState::clearEnemyDropRules()
{
    levelRewardSystem.clearEnemyDropRules();
}

void LevelState::setItemPickupRadius(float radius)
{
    worldItemManager.setPickupRadius(radius);
}

void LevelState::addWorldItem(std::unique_ptr<Item> item)
{
    worldItemManager.addItem(std::move(item));
}

void LevelState::spawnEnemyDrop(const sf::Vector2f& position)
{
    levelRewardSystem.spawnEnemyDrop(position, worldItemManager);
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
    levelHudRenderer.drawAmountNotice(
        *window,
        static_cast<std::uint64_t>(player.getHealNoticeAmount()),
        position,
        sf::Color(112, 235, 145));
}

void LevelState::completeEncounter(int encounterIndex)
{
    levelEncounterSystem.completeEncounter(encounterIndex);
}

bool LevelState::areAllEncountersCompleted() const
{
    return levelEncounterSystem.areAllEncountersCompleted();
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

void LevelState::playSoundEffect(const std::string& id) const
{
    if (game != nullptr)
    {
        game->getAudioManager().playEffect(id);
    }
}

void LevelState::setPlayerDamageFlashColor(const sf::Color& color)
{
    playerDamageFlashColor = color;
}

void LevelState::setBackground(
    const std::string& backgroundPath,
    const LevelWorldBounds& newWorldBounds)
{
    levelSceneSystem.setBackground(
        backgroundPath,
        newWorldBounds,
        getPlayerPosition());
}

bool LevelState::isPlayerMovementBlocked() const
{
    return levelEncounterSystem.isPlayerMovementBlocked();
}

std::optional<LevelArenaBounds> LevelState::getActiveArenaBounds() const
{
    return levelEncounterSystem.getActiveArenaBounds();
}

const sf::View& LevelState::getCameraView() const
{
    return levelSceneSystem.getCameraView();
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

void LevelState::spawnEraGemFragment(
    LevelEra era,
    const sf::Vector2f& position,
    float pickupRadius,
    std::function<void()> onCollected)
{
    if (!eraGemCinematicSystem.hasFragment())
    {
        eraGemRenderer.loadTextures();
    }

    eraGemCinematicSystem.spawnFragment(
        era,
        position,
        pickupRadius,
        std::move(onCollected));
}

bool LevelState::hasEraGemFragment() const
{
    return eraGemCinematicSystem.hasFragment();
}

bool LevelState::isGemCinematicActive() const
{
    return eraGemCinematicSystem.isCinematicActive();
}

bool LevelState::isWhitePortalOpen() const
{
    return eraGemCinematicSystem.isPortalOpen();
}
