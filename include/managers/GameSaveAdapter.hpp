#pragma once

#include "include/levels/LevelTree.hpp"
#include "include/managers/Savemanager.hpp"
#include "include/shop/ShopSystem.hpp"

#include <array>

class GameSaveAdapter
{
public:
    static SaveData build(
        const LevelTree& levelTree,
        const shop::ShopSystem& shopSystem,
        const std::array<bool, 3>& gemFragments,
        LevelEra lastPlayedEra,
        int lastPlayedLevelNumber);
    static std::array<bool, 3> restore(
        const SaveData& data,
        LevelTree& levelTree,
        shop::ShopSystem& shopSystem);
};
