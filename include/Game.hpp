#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <functional>
#include <cstdint>
#include "include/managers/AudioManager.hpp"
#include "include/ShopUpgrade.hpp"
#include "include/managers/Savemanager.hpp"
#include "include/State.hpp"
#include "stack.hpp"
#include "include/item/Inventory.hpp"
#include "include/levels/LevelTree.hpp"
#include <string>
#include <vector>
#include <array>

class Player;

class Game
{
    private:
        std::unique_ptr<sf::RenderWindow> window;
        Designar::DynStack<std::shared_ptr<State>> states;
        std::array<bool, 3> gemFragments{false, false, false};
        LevelTree levelTree;
        bool hasActiveEra = false;
        bool unlockAllLevels = false;
        std::string cheatBuffer;
        LevelEra activeEra = LevelEra::Past;
        LevelInfo::Type lastPlayedType = LevelInfo::Type::Level;
        LevelEra lastPlayedEra = LevelEra::Past;
        int lastPlayedLevelNumber = 1;
        std::uint64_t accumulatedCoins = 0;
        std::vector<int> pendingMedkitHealAmounts;
        std::vector<std::string> ownedWeaponIds;
        WeaponInventoryOrder weaponInventoryOrder =
            WeaponInventoryOrder::Damage;
        ShopUpgradeCatalog shopUpgradeCatalog;
        ShopUpgradeLevels shopUpgradeLevels;
        WeaponUpgradeLevels weaponUpgradeLevels;
        std::function<void()> pendingTransition;
        AudioManager audioManager;
        void initializeShopUpgradeCatalog();
        void initializeLevelTreeStates();

        struct IrisTransition
        {
            enum class Phase
            {
                Inactive,
                Closing,
                Opening
            };

            Phase phase = Phase::Inactive;
            float progress = 0.f;
            float closeDuration = 0.45f;
            float openDuration = 0.45f;
            sf::Vector2f center{0.f, 0.f};
            std::function<void()> onMidpoint;
        };

        IrisTransition irisTransition;
        void updateIrisTransition(float deltaTime);
        void drawIrisTransition();

    public:
    Game();
    ~Game();
    
    void pushState(std::shared_ptr<State> state);
    void popState();
    void returnToMainMenu();
    void startCredits();
    void startFinalBossEnding(bool victory);
    void returnToLobby();
    void retryCurrentLevel();
    void startNextLevel();
    bool startNewGame();
    void enableUnlockAllLevels();
    bool areAllLevelsUnlocked() const;
    bool processCheatEvent(const sf::Event& event);
    void applyAdminBenefits(Player& player) const;
    bool startLevel(LevelEra era, int number);
    bool startMiniBoss(LevelEra era);
    bool startFinalBoss();
    bool selectEra(LevelEra era);
    const Designar::MTreeNode<LevelInfo>* getCurrentLevel() const;
    bool completeCurrentLevel();
    bool canFightCurrentMiniBoss() const;
    bool completeCurrentMiniBoss();
    bool canFightFinalBoss() const;
    bool completeFinalBoss();
    void addAccumulatedCoins(std::uint64_t amount);
    std::uint64_t getAccumulatedCoins() const;
    const ShopUpgradeCatalog& getShopUpgradeCatalog() const;
    int getShopUpgradeLevel(
        const std::string& category,
        const std::string& upgradeId) const;
    int getWeaponUpgradeLevel(
        const std::string& weaponId,
        const std::string& upgradeId) const;
    std::uint64_t getShopUpgradePrice(
        const std::string& category,
        const std::string& upgradeId,
        const std::string& weaponId = "") const;
    bool purchaseShopUpgrade(
        const std::string& category,
        const std::string& upgradeId,
        const std::string& weaponId = "");
    const std::vector<int>& getPendingMedkitHealAmounts() const;
    void applyPendingMedkits(Player& player);
    void applyShopUpgrades(Player& player) const;
    const std::vector<std::string>& getOwnedWeaponIds() const;
    bool ownsWeapon(const std::string& weaponId) const;
    bool addOwnedWeapon(const std::string& weaponId);
    std::string getTopOwnedWeaponIdExcept(
        const std::string& excludedWeaponId = "") const;
    WeaponInventoryOrder getWeaponInventoryOrder() const;
    void setWeaponInventoryOrder(WeaponInventoryOrder order);
    const LevelTree& getLevelTree() const;
    void startIrisTransition(
            const sf::Vector2f& screenCenter,
            std::function<void()> onMidpoint,
            float closeDuration = 0.45f,
            float openDuration = 0.45f);
        bool isTransitioning() const;
    void requestPopState();
    SaveData buildSaveData() const;
    bool saveGameToSlot(int slot) const;
    bool loadGameFromSlot(int slot);
    bool collectGemFragment(LevelEra era);
    bool hasGemFragment(LevelEra era) const;
    int getCollectedGemFragmentCount() const;
    bool hasAllGemFragments() const;
    void launchFinalBossFromVictory();
    void run();
    AudioManager& getAudioManager();
};