#pragma once

#include "include/ShopUpgrade.hpp"
#include "include/item/Inventory.hpp"
#include "include/levels/LevelTree.hpp"

#include <cstdint>
#include <string>
#include <vector>

struct SaveData;
class Player;

namespace shop
{
enum class PurchaseResult
{
    Purchased,
    InsufficientFunds,
    MaximumLevel,
    InvalidUpgrade,
    WeaponNotUnlocked
};

class ShopSystem
{
public:
    const ShopUpgradeCatalog& getCatalog() const;
    std::uint64_t getAccumulatedCoins() const;
    void addAccumulatedCoins(std::uint64_t amount);
    void setAccumulatedCoins(std::uint64_t amount);

    int getUpgradeLevel(
        const std::string& category,
        const std::string& upgradeId) const;
    int getWeaponUpgradeLevel(
        const std::string& weaponId,
        const std::string& upgradeId) const;
    std::uint64_t getPrice(
        const std::string& category,
        const std::string& upgradeId,
        const std::string& weaponId = "") const;
    PurchaseResult purchase(
        const std::string& category,
        const std::string& upgradeId,
        const std::string& weaponId = "");

    const std::vector<int>& getPendingMedkitHealAmounts() const;
    void applyPendingMedkits(Player& player);
    void applyUpgrades(
        Player& player,
        LevelEra activeEra,
        LevelEra lastPlayedEra,
        int lastPlayedLevelNumber) const;

    const std::vector<std::string>& getOwnedWeaponIds() const;
    bool ownsWeapon(const std::string& weaponId) const;
    bool addOwnedWeapon(const std::string& weaponId);
    std::string getTopOwnedWeaponIdExcept(
        const std::string& excludedWeaponId = "") const;
    WeaponInventoryOrder getWeaponInventoryOrder() const;
    void setWeaponInventoryOrder(WeaponInventoryOrder order);

    void reset();
    void writeSaveData(SaveData& data) const;
    void readSaveData(const SaveData& data);

private:
    std::uint64_t accumulatedCoins = 0;
    std::vector<int> pendingMedkitHealAmounts;
    std::vector<std::string> ownedWeaponIds;
    WeaponInventoryOrder weaponInventoryOrder =
        WeaponInventoryOrder::Damage;
    ShopUpgradeLevels shopUpgradeLevels;
    WeaponUpgradeLevels weaponUpgradeLevels;
};
}
