#pragma once

#include "include/ShopUpgrade.hpp"
#include "include/json.hpp"
#include <array.hpp>
#include <array>
#include <cstdint>
#include <string>

struct SaveData
{
    std::string savedAt;
    std::string currentEra = "PASADO";
    int levelId = 1;
    std::uint64_t accumulatedCoins = 0;
    Designar::DynArray<std::string> ownedWeaponIds;
    int weaponInventoryOrder = 0;
    bool hasOwnedWeaponData = false;

    Designar::DynArray<int> pendingMedkitHealAmounts;
    Designar::DynArray<std::string> completedNodes;
    std::array<bool, 3> gemFragments{false, false, false};
    bool hasGemFragmentData = false;
    ShopUpgradeLevels shopUpgradeLevels;
    WeaponUpgradeLevels weaponUpgradeLevels;
};

class SaveManager
{
public:
    static constexpr int SlotCount = 3;

    static std::string getSlotFilepath(int slot);
    static bool saveSlot(int slot, const SaveData& data);
    static bool loadSlot(int slot, SaveData& outData);
    static bool hasSlot(int slot);
    static bool deleteSlot(int slot);

    static bool saveGame(
        const SaveData& data,
        const std::string& filepath = "saves/savegame.json");
    static bool loadGame(
        SaveData& outData,
        const std::string& filepath = "saves/savegame.json");
    static bool hasSaveFile(
        const std::string& filepath = "saves/savegame.json");
};