#include "include/levels/LevelStateRegistry.hpp"

#include "include/levels/FinalBossLevel.hpp"
#include "include/levels/Level_future/FutureLevel1.hpp"
#include "include/levels/Level_future/FutureLevel2.hpp"
#include "include/levels/Level_future/FutureMiniBoss.hpp"
#include "include/levels/Level_present/level2.hpp"
#include "include/levels/Level_present/level2_present.hpp"
#include "include/levels/Level_present/level3_present.hpp"
#include "include/levels/level_past/Level1.hpp"
#include "include/levels/level_past/PastLevel2.hpp"
#include "include/levels/level_past/PastLevel3.hpp"

#include <stdexcept>
#include <utility>

namespace
{
void bindState(
    LevelTree& levelTree,
    LevelInfo::Type type,
    LevelEra era,
    int number,
    LevelStateFactory factory)
{
    if (!levelTree.bind_state(type, era, number, std::move(factory)))
    {
        throw std::logic_error("No se pudo registrar una fabrica de nivel");
    }
}
}

void registerLevelStateFactories(LevelTree& levelTree)
{
    bindState(
        levelTree,
        LevelInfo::Type::MiniBoss,
        LevelEra::Past,
        0,
        [](sf::RenderWindow* window, Game* game) -> std::shared_ptr<State>
        {
            return std::make_shared<PastLevel3>(window, game);
        });

    bindState(
        levelTree,
        LevelInfo::Type::Level,
        LevelEra::Past,
        1,
        [](sf::RenderWindow* window, Game* game) -> std::shared_ptr<State>
        {
            return std::make_shared<Level1>(window, game);
        });

    bindState(
        levelTree,
        LevelInfo::Type::Level,
        LevelEra::Past,
        2,
        [](sf::RenderWindow* window, Game* game) -> std::shared_ptr<State>
        {
            return std::make_shared<PastLevel2>(window, game);
        });

    bindState(
        levelTree,
        LevelInfo::Type::Level,
        LevelEra::Present,
        1,
        [](sf::RenderWindow* window, Game* game) -> std::shared_ptr<State>
        {
            return std::make_shared<Level2>(window, game);
        });

    bindState(
        levelTree,
        LevelInfo::Type::Level,
        LevelEra::Present,
        2,
        [](sf::RenderWindow* window, Game* game) -> std::shared_ptr<State>
        {
            return std::make_shared<Level2Present>(window, game);
        });

    bindState(
        levelTree,
        LevelInfo::Type::MiniBoss,
        LevelEra::Present,
        0,
        [](sf::RenderWindow* window, Game* game) -> std::shared_ptr<State>
        {
            return std::make_shared<Level3Present>(window, game);
        });

    bindState(
        levelTree,
        LevelInfo::Type::Level,
        LevelEra::Future,
        1,
        [](sf::RenderWindow* window, Game* game) -> std::shared_ptr<State>
        {
            return std::make_shared<FutureLevel1>(window, game);
        });

    bindState(
        levelTree,
        LevelInfo::Type::Level,
        LevelEra::Future,
        2,
        [](sf::RenderWindow* window, Game* game) -> std::shared_ptr<State>
        {
            return std::make_shared<FutureLevel2>(window, game);
        });

    bindState(
        levelTree,
        LevelInfo::Type::MiniBoss,
        LevelEra::Future,
        0,
        [](sf::RenderWindow* window, Game* game) -> std::shared_ptr<State>
        {
            return std::make_shared<FutureMiniBoss>(window, game);
        });

    bindState(
        levelTree,
        LevelInfo::Type::FinalBoss,
        LevelEra::None,
        0,
        [](sf::RenderWindow* window, Game* game) -> std::shared_ptr<State>
        {
            return std::make_shared<FinalBossLevel>(window, game);
        });
}
