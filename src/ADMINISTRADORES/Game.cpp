#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/Player.hpp"
#include "include/managers/GameSaveAdapter.hpp"
#include "include/levels/LevelStateRegistry.hpp"
#include "include/State.hpp"
#include "include/States/Menu.hpp"
#include "include/States/LobbyState.hpp"
#include "include/States/CreditsState.hpp"
#include "include/States/VideoIntroState.hpp"
#include <utility>
#include <algorithm>
#include <cctype>

Game::Game() 
{
    registerLevelStateFactories(levelTree);
    audioManager.loadEffect(
        "lasershoot",
        "assets/sound/effect/lasershoot.mp3");
    audioManager.loadEffect(
        "shoot",
        "assets/sound/effect/shoot.mp3");
    audioManager.loadEffect(
        "medkit",
        "assets/sound/effect/meditkit.mp3");
    audioManager.loadEffect(
        "pausa",
        "assets/sound/effect/pausa.mp3");
    audioManager.loadEffect(
        "damage",
        "assets/sound/effect/damage.mp3");
    audioManager.loadEffect(
        "coin",
        "assets/sound/effect/coin.wav");
    audioManager.loadEffect(
        "explosion",
        "assets/sound/effect/explosion.wav");
    audioManager.loadEffect(
        "cash",
        "assets/sound/effect/cash.wav");
    audioManager.loadEffect(
        "jump",
        "assets/sound/effect/jump.mp3");
    audioManager.loadEffect(
        "maduro",
        "assets/sound/effect/maduro.mpeg");
    audioManager.loadMusic(
        "pasado1",
        "assets/sound/music/pasdo1.wav");
    audioManager.loadMusic(
        "prehistoria",
        "assets/sound/music/prehistoria.wav");
    audioManager.loadMusic(
        "dragon",
        "assets/sound/music/dragon.wav");
    audioManager.loadMusic(
        "china",
        "assets/sound/music/china.wav");
    audioManager.loadMusic(
        "presente2",
        "assets/sound/music/presente2.wav");
    audioManager.loadMusic(
        "presente3",
        "assets/sound/music/presente3.wav");
    audioManager.loadMusic(
        "futuro2",
        "assets/sound/music/futuro2.wav");
    audioManager.loadMusic(
        "futuro1",
        "assets/sound/music/futuro1.wav");
    audioManager.loadMusic(
        "futuro3",
        "assets/sound/music/futuro3.wav");
    audioManager.loadMusic(
        "jefefinal",
        "assets/sound/music/jefefinal.wav");
    audioManager.loadMusic(
        "tienda",
        "assets/sound/music/tienda.wav");
    audioManager.loadMusic(
        "menu",
        "assets/sound/music/menu.wav");
    audioManager.loadMusic(
        "lobby",
        "assets/sound/music/lobby.wav");
    audioManager.loadMusic(
        "intro",
        "assets/sound/music/intro.wav");
    audioManager.loadMusic(
        "creditos",
        "assets/sound/music/creditos.wav");
    window = std::make_unique<sf::RenderWindow>(
        sf::VideoMode::getDesktopMode(),
        GameConfig::Window::Title,
        sf::State::Fullscreen);
    window->setFramerateLimit(GameConfig::Window::FrameRateLimit);
    pushState(std::make_shared<Menu>(window.get(), this));
    
}

Game::~Game() {}

void Game::pushState(std::shared_ptr<State> state)
{
    states.push(std::move(state));
}

void Game::popState()
{
    if (!states.is_empty())
    {
        states.pop();
    }
}

void Game::returnToMainMenu()
{
    pendingTransition = [this]()
    {
        states.clear();
        levelTree.release_all_states();
        audioManager.stopMusic();
        hasActiveEra = false;
        unlockAllLevels = false;
        cheatBuffer.clear();
        pushState(std::make_unique<Menu>(window.get(), this));
    };
}

void Game::returnToLobby()
{
    pendingTransition = [this]()
    {
        states.clear();
        levelTree.release_all_states();
        hasActiveEra = false;
        pushState(std::make_shared<LobbyState>(window.get(), this));
    };
}

void Game::startCredits()
{
    pendingTransition = [this]()
    {
        states.clear();
        levelTree.release_all_states();
        hasActiveEra = false;
        pushState(std::make_shared<CreditsState>(window.get(), this));
    };
}

void Game::startFinalBossEnding(bool victory)
{
    pendingTransition = [this, victory]()
    {
        states.clear();
        levelTree.release_all_states();
        hasActiveEra = false;

        const char* imageDirectory = victory
            ? GameConfig::FinalEnding::GoodImageDirectory
            : GameConfig::FinalEnding::BadImageDirectory;
        pushState(std::make_shared<VideoIntroState>(
            window.get(),
            this,
            imageDirectory,
            VideoIntroState::Completion::Credits));
    };
}

void Game::retryCurrentLevel()
{
    pendingTransition = [this]()
    {
        audioManager.stopMusic();
        popState();
        popState();
        levelTree.release_node_state(
            lastPlayedType,
            lastPlayedEra,
            lastPlayedLevelNumber);
        hasActiveEra = false;

        if (lastPlayedType == LevelInfo::Type::MiniBoss)
        {
            startMiniBoss(lastPlayedEra);
        }
        else if (lastPlayedType == LevelInfo::Type::FinalBoss)
        {
            startFinalBoss();
        }
        else
        {
            startLevel(lastPlayedEra, lastPlayedLevelNumber);
        }
    };

}

void Game::startNextLevel()
{
    pendingTransition = [this]()
    {
        popState();
        popState();
        levelTree.release_node_state(
            lastPlayedType,
            lastPlayedEra,
            lastPlayedLevelNumber);
        hasActiveEra = false;

        if (unlockAllLevels)
        {
            return;
        }

        const auto* nextLevel = levelTree.get_next_level(lastPlayedEra);
        if (nextLevel != nullptr &&
            startLevel(lastPlayedEra, nextLevel->get_key().number))
        {
            return;
        }

        if (levelTree.can_fight_mini_boss(lastPlayedEra) &&
            startMiniBoss(lastPlayedEra))
        {
            return;
        }

        states.clear();
        levelTree.release_all_states();
        pushState(std::make_shared<LobbyState>(window.get(), this));
    };
}

bool Game::startNewGame()
{
    if (hasActiveEra)
    {
        return false;
    }

    levelTree.reset_progress();
    gemFragments = {false, false, false};
    shopSystem.reset();
    if (unlockAllLevels)
    {
        shopSystem.setAccumulatedCoins(GameConfig::Admin::CheatCoins);
    }
    pushState(std::make_shared<LobbyState>(window.get(), this));

    return true;
}

void Game::enableUnlockAllLevels()
{
    unlockAllLevels = true;
}

bool Game::areAllLevelsUnlocked() const
{
    return unlockAllLevels;
}

void Game::applyAdminBenefits(Player& player) const
{
    if (!unlockAllLevels)
    {
        return;
    }

    player.setMaxHp(std::max(
        player.getMaxHp(),
        GameConfig::Admin::CheatPlayerMaxHealth));
    player.setHp(player.getMaxHp());
    player.setAccumulatedCoins(shopSystem.getAccumulatedCoins());
}

bool Game::processCheatEvent(const sf::Event& event)
{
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

    constexpr char SecretCode[] = "PAJAYU";
    constexpr std::size_t SecretLength = 6;

    cheatBuffer.push_back(static_cast<char>(std::toupper(raw)));
    if (cheatBuffer.size() > SecretLength)
    {
        cheatBuffer.erase(0, cheatBuffer.size() - SecretLength);
    }

    if (cheatBuffer == SecretCode)
    {
        cheatBuffer.clear();
        const bool wasUnlocked = unlockAllLevels;
        enableUnlockAllLevels();
        if (!wasUnlocked)
        {
            shopSystem.addAccumulatedCoins(GameConfig::Admin::CheatCoins);
        }
        return !wasUnlocked;
    }

    return false;
}

bool Game::startLevel(LevelEra era, int number)
{
    if (!canStartLevel(era, number) || !selectEra(era))
    {
        return false;
    }

    std::shared_ptr<State> levelState = levelTree.enter_node(
        LevelInfo::Type::Level,
        era,
        number,
        window.get(),
        this);

    if (!levelState)
    {
        hasActiveEra = false;
        return false;
    }

    const char* musicId = nullptr;
    switch (era)
    {
    case LevelEra::Past:
        musicId = number == 1 ? "pasado1" : "prehistoria";
        break;
    case LevelEra::Present:
        musicId = number == 1 ? "china" : "presente2";
        break;
    case LevelEra::Future:
        musicId = number == 1 ? "futuro1" : "futuro2";
        break;
    case LevelEra::None:
        break;
    }

    if (musicId == nullptr)
    {
        audioManager.stopMusic();
    }
    else
    {
        audioManager.playMusic(musicId);
    }

    lastPlayedType = LevelInfo::Type::Level;
    lastPlayedEra = era;
    lastPlayedLevelNumber = number;
    pushState(std::move(levelState));
    return true;
}

bool Game::startMiniBoss(LevelEra era)
{
    if (!canStartMiniBoss(era) || !selectEra(era))
    {
        return false;
    }

    std::shared_ptr<State> bossState = levelTree.enter_node(
        LevelInfo::Type::MiniBoss,
        era,
        0,
        window.get(),
        this);

    if (!bossState)
    {
        hasActiveEra = false;
        return false;
    }

    const char* musicId = nullptr;
    switch (era)
    {
    case LevelEra::Past:
        musicId = "dragon";
        break;
    case LevelEra::Present:
        musicId = "presente3";
        break;
    case LevelEra::Future:
        musicId = "futuro3";
        break;
    case LevelEra::None:
        break;
    }

    if (musicId != nullptr)
    {
        audioManager.playMusic(musicId);
    }

    lastPlayedType = LevelInfo::Type::MiniBoss;
    lastPlayedEra = era;
    lastPlayedLevelNumber = 0;
    pushState(std::move(bossState));
    return true;
}

bool Game::startFinalBoss()
{
    if (!canStartFinalBoss())
    {
        return false;
    }

    std::shared_ptr<State> bossState = levelTree.enter_node(
        LevelInfo::Type::FinalBoss,
        LevelEra::None,
        0,
        window.get(),
        this);

    if (!bossState)
    {
        return false;
    }

    audioManager.playMusic("jefefinal");

    lastPlayedType = LevelInfo::Type::FinalBoss;
    lastPlayedEra = LevelEra::None;
    lastPlayedLevelNumber = 0;
    pushState(std::move(bossState));
    return true;
}

bool Game::selectEra(LevelEra era)
{
    if (!canSelectEra(era))
    {
        return false;
    }

    activeEra = era;
    hasActiveEra = true;
    return true;
}

bool Game::canSelectEra(LevelEra era) const
{
    const auto* finalBoss =
        levelTree.get_node(LevelInfo::Type::FinalBoss, LevelEra::None);
    return !hasActiveEra &&
           levelTree.get_mini_boss(era) != nullptr &&
           !levelTree.is_era_completed(era) &&
           (finalBoss == nullptr || !finalBoss->get_key().completed);
}

bool Game::canEnterEra(LevelEra era) const
{
    return canSelectEra(era) &&
           (levelTree.get_next_level(era) != nullptr ||
            canFightMiniBoss(era));
}

bool Game::canStartLevel(LevelEra era, int number) const
{
    if (!canSelectEra(era))
    {
        return false;
    }

    const auto* level =
        levelTree.get_node(LevelInfo::Type::Level, era, number);
    if (level == nullptr || !level->get_key().has_state())
    {
        return false;
    }

    if (unlockAllLevels)
    {
        return true;
    }

    const auto* nextLevel = levelTree.get_next_level(era);
    return nextLevel != nullptr &&
           nextLevel->get_key().number == number;
}

bool Game::canStartMiniBoss(LevelEra era) const
{
    const auto* miniBoss = levelTree.get_mini_boss(era);
    return canFightMiniBoss(era) &&
           miniBoss != nullptr &&
           miniBoss->get_key().has_state();
}

bool Game::canFightMiniBoss(LevelEra era) const
{
    return canSelectEra(era) &&
           (unlockAllLevels || levelTree.can_fight_mini_boss(era));
}

const Designar::MTreeNode<LevelInfo>* Game::getCurrentLevel() const
{
    return hasActiveEra ? levelTree.get_next_level(activeEra) : nullptr;
}

bool Game::completeCurrentLevel()
{
    if (!hasActiveEra)
    {
        return false;
    }

    if (!unlockAllLevels)
    {
        if (!levelTree.complete_next_level(activeEra))
        {
            return false;
        }
    }

    hasActiveEra = false;
    return true;
}

bool Game::canFightCurrentMiniBoss() const
{
    return hasActiveEra &&
           (unlockAllLevels || levelTree.can_fight_mini_boss(activeEra));
}

bool Game::completeCurrentMiniBoss()
{
    if (!hasActiveEra)
    {
        return false;
    }

    if (!unlockAllLevels)
    {
        if (!canFightCurrentMiniBoss() || !levelTree.complete_mini_boss(activeEra))
        {
            return false;
        }
    }

    hasActiveEra = false;
    return true;
}

bool Game::canFightFinalBoss() const
{
    const auto* finalBoss =
        levelTree.get_node(LevelInfo::Type::FinalBoss, LevelEra::None);
    return !hasActiveEra && finalBoss != nullptr &&
           !finalBoss->get_key().completed &&
           (unlockAllLevels || levelTree.can_fight_final_boss());
}

bool Game::canStartFinalBoss() const
{
    const auto* finalBoss =
        levelTree.get_node(LevelInfo::Type::FinalBoss, LevelEra::None);
    return canFightFinalBoss() &&
           finalBoss != nullptr &&
           finalBoss->get_key().has_state();
}

bool Game::completeFinalBoss()
{
    if (unlockAllLevels)
    {
        return true;
    }

    return canFightFinalBoss() && levelTree.complete_final_boss();
}

bool Game::collectGemFragment(LevelEra era)
{
    std::size_t index = 0;
    switch (era)
    {
        case LevelEra::Past: index = 0; break;
        case LevelEra::Present: index = 1; break;
        case LevelEra::Future: index = 2; break;
        default: return false;
    }

    gemFragments[index] = true;

    // Marca la era y su mini-jefe como completados en LevelTree sin importar el orden
    const int levelsPerEra = levelTree.get_levels_per_era();
    for (int number = 1; number <= levelsPerEra; ++number)
    {
        levelTree.set_node_completed(
            LevelInfo::Type::Level, era, number, true);
    }
    levelTree.set_node_completed(
        LevelInfo::Type::MiniBoss, era, 0, true);
    hasActiveEra = false;

    return hasAllGemFragments();
}

bool Game::hasGemFragment(LevelEra era) const
{
    switch (era)
    {
        case LevelEra::Past: return gemFragments[0];
        case LevelEra::Present: return gemFragments[1];
        case LevelEra::Future: return gemFragments[2];
        default: return false;
    }
}

int Game::getCollectedGemFragmentCount() const
{
    return (gemFragments[0] ? 1 : 0) +
           (gemFragments[1] ? 1 : 0) +
           (gemFragments[2] ? 1 : 0);
}

bool Game::hasAllGemFragments() const
{
    return gemFragments[0] && gemFragments[1] && gemFragments[2];
}

void Game::launchFinalBossFromVictory()
{
    pendingTransition = [this]()
    {
        states.clear();
        levelTree.release_all_states();
        hasActiveEra = false;
        if (!startFinalBoss())
        {
            pushState(std::make_shared<LobbyState>(window.get(), this));
        }
    };

}

const LevelTree& Game::getLevelTree() const
{
    return levelTree;
}

shop::ShopSystem& Game::getShopSystem()
{
    return shopSystem;
}

const shop::ShopSystem& Game::getShopSystem() const
{
    return shopSystem;
}

LevelEra Game::getActiveEra() const
{
    return activeEra;
}

LevelEra Game::getLastPlayedEra() const
{
    return lastPlayedEra;
}

int Game::getLastPlayedLevelNumber() const
{
    return lastPlayedLevelNumber;
}

void Game::startIrisTransition(
    const sf::Vector2f& screenCenter,
    std::function<void()> onMidpoint,
    float closeDuration,
    float openDuration)
{
    irisTransition.start(
        screenCenter,
        std::move(onMidpoint),
        closeDuration,
        openDuration);
}

bool Game::isTransitioning() const
{
    return irisTransition.isActive();
}

void Game::run()
{
    sf::Clock clock;
    while (window->isOpen())
    {
        float deltaTime = clock.restart().asSeconds();
        audioManager.update();

        while (auto event = window->pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window->close();
                continue;
            }

            if (!states.is_empty() && !irisTransition.isClosing())
            {
                states.top()->handleEvent(*event);
            }
        }

        if (!states.is_empty() && !irisTransition.isClosing())
        {
            states.top()->update(deltaTime);
        }

        irisTransition.update(deltaTime, window->getSize());

        window->clear(sf::Color::Black);

        if (!states.is_empty())
        {
            window->setView(window->getDefaultView());
            states.top()->draw();
        }

        irisTransition.draw(*window);

        window->display();
        if (pendingTransition)
        {
            auto action = std::move(pendingTransition);
            pendingTransition = nullptr;
            action();
        }
    }
}

AudioManager& Game::getAudioManager()
{
    return audioManager;
}

void Game::requestPopState()
{
    pendingTransition = [this]()
    {
        popState();
    };
}

SaveData Game::buildSaveData() const
{
    return GameSaveAdapter::build(
        levelTree,
        shopSystem,
        gemFragments,
        lastPlayedEra,
        lastPlayedLevelNumber);
}

bool Game::saveGameToSlot(int slot) const
{
    return SaveManager::saveSlot(slot, buildSaveData());
}

bool Game::loadGameFromSlot(int slot)
{
    SaveData data;
    if (!SaveManager::loadSlot(slot, data))
    {
        return false;
    }

    gemFragments = GameSaveAdapter::restore(data, levelTree, shopSystem);

    pendingTransition = [this]()
    {
        states.clear();
        levelTree.release_all_states();
        hasActiveEra = false;
        unlockAllLevels = false;
        cheatBuffer.clear();
        pushState(std::make_shared<LobbyState>(window.get(), this));
    };

    return true;
}