#pragma once

#include "GameConfig.hpp"
#include "State.hpp"
#include "item/CoinItem.hpp"
#include <array.hpp>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "item/Item.hpp"
#include <functional>

struct LevelEnemySpawn
{
    std::string enemyType;
    sf::Vector2f position;
};

struct LevelArenaBounds
{
    float minimumX;
    float maximumX;
};

struct LevelEncounter
{
    enum class Type
    {
        LooseEnemies,
        Wave,
        Boss
    };

    enum class Trigger
    {
        AtPosition,
        AfterPrevious
    };

    Type type;
    Trigger trigger;
    float triggerX = 0.f;
    Designar::DynArray<LevelEnemySpawn> enemies;
    std::optional<LevelArenaBounds> arenaBounds;
};

struct LevelWorldBounds
{
    sf::Vector2f minimum;
    sf::Vector2f maximum;
};

class Player;

struct EnemyDropRule
{
    int chancePercent;
    std::function<std::unique_ptr<Item>()> factory;
};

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
    bool canApplyImmediateShopUpgrade(const std::string& upgradeId);
    void applyImmediateShopUpgrade(const std::string& upgradeId);

protected:
    virtual Player& getPlayer() = 0;
    virtual sf::Vector2f getPlayerPosition() const = 0;
    virtual void handleLevelEvent(sf::Event& event) = 0;
    virtual void updateLevel(
        float deltaTime,
        bool playerMovementBlocked,
        std::optional<LevelArenaBounds> activeArenaBounds) = 0;
    void triggerVictory();
    void triggerDefeat();
    virtual void drawWorld() = 0;
    virtual void drawHud() = 0;
    virtual void spawnEncounter(int encounterIndex, const LevelEncounter& encounter) = 0;

    void completeEncounter(int encounterIndex);
    bool areAllEncountersCompleted() const;
    bool completeLevelProgress();
    bool isPlayerMovementBlocked() const;
    std::optional<LevelArenaBounds> getActiveArenaBounds() const;
    const sf::View& getCameraView() const;
    void addWorldCoin(const sf::Vector2f& position);

    void addEnemyDropRule(
        int chancePercent,
        std::function<std::unique_ptr<Item>()> factory);
    void clearEnemyDropRules();
    void setItemPickupRadius(float radius);
    void addWorldItem(std::unique_ptr<Item> item);
    void spawnEnemyDrop(const sf::Vector2f& position);

private:
    enum class EncounterStatus
    {
        Pending,
        Active,
        Completed
    };

    Designar::DynArray<LevelEncounter> encounters;
    Designar::DynArray<EncounterStatus> encounterStatuses;
    LevelWorldBounds worldBounds;
    sf::View cameraView;
    float cameraFollowSpeed;
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
    std::vector<std::unique_ptr<CoinItem>> worldCoins;
    bool playerCoinCountInitialized = false;
    bool playerShopUpgradesApplied = false;
    bool levelCompleted = false;
    bool resultShown = false;
    Designar::DynArray<EnemyDropRule> enemyDropRules;
    Designar::DynArray<std::unique_ptr<Item>> worldItems;
    float itemPickupRadius = GameConfig::Item::PickupRadius;

    void processEncounterTriggers();
    bool canActivateEncounter(int encounterIndex) const;
    void updateCamera(float deltaTime);
    void updateWorldCoins(float deltaTime);
    void drawWorldCoins();
    void drawCoinCounter();
    void clampCameraCenter(sf::Vector2f& center) const;
    bool tryPickupWorldItem();
    void updateWorldItems(float deltaTime);
    void drawWorldItems();
};
