#pragma once

#include "include/GameConfig.hpp"
#include "include/State.hpp"
#include "include/item/Inventory.hpp"
#include "include/managers/WorldItemManager.hpp"
#include "include/levels/LevelState/EraGemCinematicSystem.hpp"
#include "include/levels/LevelState/EraGemCinematicRenderer.hpp"
#include "include/levels/LevelState/EraGemRenderer.hpp"
#include "include/levels/LevelState/LevelHudRenderer.hpp"
#include "include/levels/LevelState/LevelRewardSystem.hpp"
#include "include/levels/LevelState/LevelEncounterSystem.hpp"
#include "include/levels/LevelState/LevelSceneSystem.hpp"
#include "include/levels/LevelState/PlayerDamageFlash.hpp"
#include "include/levels/LevelTree.hpp"
#include <array.hpp>
#include <memory>
#include <optional>
#include <string>
#include "include/item/Item.hpp"
#include <functional>

class Player;

class LevelState : public State
{
public:
    LevelState(
        sf::RenderWindow* window,
        Game* game,
        const std::string& backgroundPath,
        Designar::DynArray<LevelEncounter> encounters,
        LevelWorldBounds worldBounds,
        float cameraFollowSpeed = GameConfig::LevelState::CameraFollowSpeed);

    void update(float deltaTime) final;
    void handleEvent(sf::Event& event) final;
    void draw() final;
    void applyShopUpgrades();
    Inventory& getPlayerInventory();

protected:
    virtual Player& getPlayer() = 0;
    virtual sf::Vector2f getPlayerPosition() const = 0;
    virtual void handleLevelEvent(sf::Event& event) = 0;
    virtual void updateLevel(
        float deltaTime,
        bool playerMovementBlocked,
        std::optional<LevelArenaBounds> activeArenaBounds) = 0;
    void triggerVictory();
    void triggerMiniBossVictory();
    void triggerDefeat();
    void playSoundEffect(const std::string& id) const;
    void setPlayerDamageFlashColor(const sf::Color& color);
    void setBackground(
        const std::string& backgroundPath,
        const LevelWorldBounds& newWorldBounds);
    virtual void drawWorld() = 0;
    virtual void drawHud() = 0;
    virtual void spawnEncounter(int encounterIndex, const LevelEncounter& encounter) = 0;

    void completeEncounter(int encounterIndex);
    bool areAllEncountersCompleted() const;
    bool completeLevelProgress();
    bool isPlayerMovementBlocked() const;
    std::optional<LevelArenaBounds> getActiveArenaBounds() const;
    const sf::View& getCameraView() const;
    void addWorldCoin(
        const sf::Vector2f& position,
        unsigned int value = GameConfig::Coin::Value);

    void addEnemyDropRule(
        int chancePercent,
        std::function<std::unique_ptr<Item>()> factory);
    void clearEnemyDropRules();
    void setItemPickupRadius(float radius);
    void addWorldItem(std::unique_ptr<Item> item);
    void spawnEnemyDrop(const sf::Vector2f& position);

    void spawnEraGemFragment(
        LevelEra era,
        const sf::Vector2f& position,
        float pickupRadius = GameConfig::Gem::PickupRadius,
        std::function<void()> onCollected = nullptr);
    bool hasEraGemFragment() const;
    bool isGemCinematicActive() const;
    bool isWhitePortalOpen() const;

private:
    LevelEncounterSystem levelEncounterSystem;
    LevelSceneSystem levelSceneSystem;
    bool playerCoinCountInitialized = false;
    bool playerHitSoundConfigured = false;
    bool playerShopUpgradesApplied = false;
    bool playerAdminBenefitsApplied = false;
    bool levelCompleted = false;
    bool resultShown = false;
    LevelRewardSystem levelRewardSystem;
    LevelHudRenderer levelHudRenderer;
    PlayerDamageFlash playerDamageFlash;
    sf::Color playerDamageFlashColor{220, 30, 30};
    WorldItemManager worldItemManager;
    EraGemRenderer eraGemRenderer;
    EraGemCinematicRenderer eraGemCinematicRenderer;

    void drawHealingNotice();

    EraGemCinematicSystem eraGemCinematicSystem;
    std::string levelCheatBuffer;
    bool processLevelCheatEvent(const sf::Event& event);
};
