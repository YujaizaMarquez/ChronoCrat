#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <functional>
#include <cstdint>
#include "include/managers/AudioManager.hpp"
#include "include/managers/Savemanager.hpp"
#include "include/State.hpp"
#include "stack.hpp"
#include "include/shop/ShopSystem.hpp"
#include "include/levels/LevelTree.hpp"
#include "include/transitions/IrisTransition.hpp"
#include <string>
#include <array>

class Player;

class Game
{
    private:
        std::unique_ptr<sf::RenderWindow> window;
        shop::ShopSystem shopSystem;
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
        std::function<void()> pendingTransition;
        AudioManager audioManager;
        bool canSelectEra(LevelEra era) const;
        IrisTransition irisTransition;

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
    bool canEnterEra(LevelEra era) const;
    bool canStartLevel(LevelEra era, int number) const;
    bool canFightMiniBoss(LevelEra era) const;
    bool canStartMiniBoss(LevelEra era) const;
    bool canStartFinalBoss() const;
    bool selectEra(LevelEra era);
    const Designar::MTreeNode<LevelInfo>* getCurrentLevel() const;
    bool completeCurrentLevel();
    bool canFightCurrentMiniBoss() const;
    bool completeCurrentMiniBoss();
    bool canFightFinalBoss() const;
    bool completeFinalBoss();
    shop::ShopSystem& getShopSystem();
    const shop::ShopSystem& getShopSystem() const;
    LevelEra getActiveEra() const;
    LevelEra getLastPlayedEra() const;
    int getLastPlayedLevelNumber() const;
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