#pragma once

#include "ShopUpgrade.hpp"
#include "item/Inventory.hpp"
#include "json.hpp"
#include <SFML/System/Vector2.hpp>
#include <array.hpp>
#include <cstdint>
#include <string>
#include <vector>

struct SaveData
{
    std::string savedAt;
    std::string currentEra = "PASADO";
    int levelId = 1;
    std::string characterId = "heroe";
    int currentHp = 250;
    int maxHp = 250;
    int playerLevel = 1;
    int exp = 0;
    sf::Vector2f position = {200.f, 500.f};
    std::uint64_t accumulatedCoins = 0;
    Designar::DynArray<std::string> ownedWeaponIds;
    int weaponInventoryOrder = 0;
    bool hasOwnedWeaponData = false;

    Designar::DynArray<std::string> defeatedBosses;
    Designar::DynArray<std::string> inventory;
    std::vector<InventoryItemSaveData> inventoryItems;
    std::size_t selectedInventorySlot = 0;
    bool hasPlayerInventoryData = false;
    Designar::DynArray<int> pendingMedkitHealAmounts;
    Designar::DynArray<std::string> completedNodes;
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