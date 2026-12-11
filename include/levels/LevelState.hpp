#pragma once

#include "GameConfig.hpp"
#include "State.hpp"
#include "item/CoinItem.hpp"
#include "item/Inventory.hpp"
#include "levels/LevelTree.hpp"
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
    Inventory& getPlayerInventory();
    std::string getTopWeaponIdExcept(
        const std::string& excludedWeaponId = "");
    bool discardWeaponFromPlayer(const std::string& weaponId);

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
    void setBackground(
        const std::string& backgroundPath,
        const LevelWorldBounds& newWorldBounds);
    virtual void drawWorld() = 0;
    virtual void drawHud() = 0;
    virtual void spawnEncounter(int encounterIndex, const LevelEncounter& encounter) = 0;
    virtual void onMedkitUsed();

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
    struct WorldCoinDrop
    {
        std::unique_ptr<CoinItem> coin;
        std::uint64_t value;
    };

    struct CoinPickupNotice
    {
        std::uint64_t value;
        sf::Vector2f position;
        float remainingTime;
    };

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
    std::vector<WorldCoinDrop> worldCoins;
    std::vector<CoinPickupNotice> coinPickupNotices;
    bool playerCoinCountInitialized = false;
    bool playerShopUpgradesApplied = false;
    bool playerAdminBenefitsApplied = false;
    bool levelCompleted = false;
    bool resultShown = false;
    Designar::DynArray<EnemyDropRule> enemyDropRules;
    Designar::DynArray<std::unique_ptr<Item>> worldItems;
    float itemPickupRadius = GameConfig::Item::PickupRadius;

    void processEncounterTriggers();
    bool canActivateEncounter(int encounterIndex) const;
    void updateCamera(float deltaTime);
    void updateCoinPickupNotices(float deltaTime);
    void updateWorldCoins(float deltaTime);
    void drawWorldCoins();
    void drawCoinPickupNotices();
    void drawCoinCounter();
    void clampCameraCenter(sf::Vector2f& center) const;
    bool tryPickupWorldItem();
    void updateWorldItems(float deltaTime);
    void drawWorldItems();
    void drawHealingNotice();
    void drawAmountNotice(
        std::uint64_t amount,
        const sf::Vector2f& position,
        const sf::Color& color);

    enum class GemCinematicPhase
    {
        None,
        FragmentAcquired,
        Orbiting,
        Merging,
        WhiteFlash,
        PortalOpen
    };

    bool eraGemSpawned = false;
    bool eraGemCollected = false;
    LevelEra eraGemEra = LevelEra::None;
    sf::Vector2f eraGemPosition{0.f, 0.f};
    float eraGemPickupRadius = GameConfig::Gem::PickupRadius;
    float eraGemPulseTimer = 0.f;
    std::function<void()> onEraGemCollected;

    GemCinematicPhase gemCinematicPhase = GemCinematicPhase::None;
    float gemCinematicTimer = 0.f;
    float gemPortalAnimTimer = 0.f;
    float gemFlashAlpha = 0.f;
    sf::Vector2f gemCinematicCenter{0.f, 0.f};
    sf::Vector2f gemPortalGroundPosition{0.f, 0.f};
    bool isPlayerNearWhitePortal() const;

    bool gemTexturesAttempted = false;
    bool gemFragmentTextureLoaded = false;
    bool gemCompleteTextureLoaded = false;
    sf::Texture gemFragmentTexture;
    sf::Texture gemCompleteTexture;

    void ensureGemTexturesLoaded();
    void updateEraGemFragment(float deltaTime);
    void updateGemCinematic(float deltaTime);
    void drawEraGemFragment();
    void drawGemCinematicWorld();
    void drawGemCinematicOverlay();
    void drawGemFragmentVisual(
        const sf::Vector2f& position,
        float scaleMultiplier,
        const sf::Color& auraColor,
        float rotationDeg);
    void drawCompleteGemVisual(
        const sf::Vector2f& position,
        float scaleMultiplier,
        float pulse);
    void drawWhitePortal(
        const sf::Vector2f& center,
        float openFactor,
        float time);
    int gemCollectedCountForBanner = 0;
    void drawGemBannerText(
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);
};
