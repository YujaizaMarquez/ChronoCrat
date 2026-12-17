#include "include/shop/ShopSystem.hpp"

#include "include/GameConfig.hpp"
#include "include/Player.hpp"
#include "include/item/DefensiveEquipmentItem.hpp"
#include "include/item/ItemFactory.hpp"
#include "include/item/Medkit.hpp"
#include "include/item/MeleeWeaponItem.hpp"
#include "include/item/Weapon.hpp"
#include "include/managers/Savemanager.hpp"
#include "include/shop/UpgradeCatalog.hpp"

#include <algorithm>
#include <memory>
#include <utility>

namespace
{
bool isWeaponUpgrade(const std::string& upgradeId)
{
    return upgradeId == ShopUpgradeIds::WeaponDamage ||
           upgradeId == ShopUpgradeIds::FireRate ||
           upgradeId == ShopUpgradeIds::MagazineCapacity ||
           upgradeId == ShopUpgradeIds::WeaponRange;
}

EquipmentEra levelEraToEquipmentEra(LevelEra era)
{
    switch (era)
    {
        case LevelEra::Past: return EquipmentEra::Past;
        case LevelEra::Present: return EquipmentEra::Present;
        case LevelEra::Future: return EquipmentEra::Future;
        default: return EquipmentEra::None;
    }
}
}

namespace shop
{
const ShopUpgradeCatalog& ShopSystem::getCatalog() const
{
    return getUpgradeCatalog();
}

std::uint64_t ShopSystem::getAccumulatedCoins() const
{
    return accumulatedCoins;
}

void ShopSystem::addAccumulatedCoins(std::uint64_t amount)
{
    accumulatedCoins += amount;
}

void ShopSystem::setAccumulatedCoins(std::uint64_t amount)
{
    accumulatedCoins = amount;
}

int ShopSystem::getUpgradeLevel(
    const std::string& category,
    const std::string& upgradeId) const
{
    const auto categoryEntry = shopUpgradeLevels.find(category);
    if (categoryEntry == shopUpgradeLevels.end())
    {
        return 0;
    }

    const auto upgradeEntry = categoryEntry->second.find(upgradeId);
    return upgradeEntry == categoryEntry->second.end()
        ? 0
        : upgradeEntry->second;
}

int ShopSystem::getWeaponUpgradeLevel(
    const std::string& weaponId,
    const std::string& upgradeId) const
{
    const auto weaponEntry = weaponUpgradeLevels.find(weaponId);
    if (weaponEntry == weaponUpgradeLevels.end())
    {
        return 0;
    }

    const auto upgradeEntry = weaponEntry->second.find(upgradeId);
    return upgradeEntry == weaponEntry->second.end()
        ? 0
        : upgradeEntry->second;
}

std::uint64_t ShopSystem::getPrice(
    const std::string& category,
    const std::string& upgradeId,
    const std::string& weaponId) const
{
    if (category == ShopUpgradeIds::Health &&
        upgradeId == ShopUpgradeIds::Medkit)
    {
        return weaponId.empty() ? GameConfig::Medkit::ShopPrice : 0;
    }

    const ShopUpgradeCatalog& catalog = getCatalog();
    const auto categoryEntry = catalog.find(category);
    if (categoryEntry == catalog.end())
    {
        return 0;
    }

    const auto upgradeEntry = categoryEntry->second.find(upgradeId);
    if (upgradeEntry == categoryEntry->second.end())
    {
        return 0;
    }

    int level = 0;
    if (isWeaponUpgrade(upgradeId))
    {
        if (category != ShopUpgradeIds::Weapons ||
            weaponId.empty() ||
            getUpgradeLevel(category, weaponId) == 0)
        {
            return 0;
        }
        level = getWeaponUpgradeLevel(weaponId, upgradeId);
    }
    else
    {
        if (!weaponId.empty())
        {
            return 0;
        }
        level = getUpgradeLevel(category, upgradeId);
    }

    if (level >= upgradeEntry->second.maximumLevel)
    {
        return 0;
    }
    return upgradeEntry->second.basePrice +
           upgradeEntry->second.priceIncrease *
               static_cast<std::uint64_t>(level);
}

PurchaseResult ShopSystem::purchase(
    const std::string& category,
    const std::string& upgradeId,
    const std::string& weaponId)
{
    if (category == ShopUpgradeIds::Health &&
        upgradeId == ShopUpgradeIds::Medkit)
    {
        const std::uint64_t price = getPrice(category, upgradeId, weaponId);
        if (price == 0)
        {
            return PurchaseResult::InvalidUpgrade;
        }
        if (accumulatedCoins < price)
        {
            return PurchaseResult::InsufficientFunds;
        }

        pendingMedkitHealAmounts.push_back(Medkit::rollHealAmount());
        accumulatedCoins -= price;
        return PurchaseResult::Purchased;
    }

    const ShopUpgradeCatalog& catalog = getCatalog();
    const auto categoryEntry = catalog.find(category);
    if (categoryEntry == catalog.end())
    {
        return PurchaseResult::InvalidUpgrade;
    }

    const auto upgradeEntry = categoryEntry->second.find(upgradeId);
    if (upgradeEntry == categoryEntry->second.end())
    {
        return PurchaseResult::InvalidUpgrade;
    }

    const bool weaponUpgrade = isWeaponUpgrade(upgradeId);
    if (weaponUpgrade &&
        (category != ShopUpgradeIds::Weapons ||
         weaponId.empty() ||
         getUpgradeLevel(category, weaponId) == 0))
    {
        return PurchaseResult::WeaponNotUnlocked;
    }
    if (!weaponUpgrade && !weaponId.empty())
    {
        return PurchaseResult::InvalidUpgrade;
    }

    const int currentLevel = weaponUpgrade
        ? getWeaponUpgradeLevel(weaponId, upgradeId)
        : getUpgradeLevel(category, upgradeId);
    if (currentLevel >= upgradeEntry->second.maximumLevel)
    {
        return PurchaseResult::MaximumLevel;
    }

    const std::uint64_t price = getPrice(category, upgradeId, weaponId);
    if (accumulatedCoins < price)
    {
        return PurchaseResult::InsufficientFunds;
    }

    accumulatedCoins -= price;
    if (weaponUpgrade)
    {
        weaponUpgradeLevels[weaponId][upgradeId] = currentLevel + 1;
    }
    else
    {
        shopUpgradeLevels[category][upgradeId] = currentLevel + 1;
        if (category == ShopUpgradeIds::Weapons &&
            upgradeEntry->second.unlocksWeapon)
        {
            addOwnedWeapon(upgradeId);
        }
    }
    return PurchaseResult::Purchased;
}

const std::vector<int>& ShopSystem::getPendingMedkitHealAmounts() const
{
    return pendingMedkitHealAmounts;
}

void ShopSystem::applyPendingMedkits(Player& player)
{
    for (std::size_t index = 0; index < pendingMedkitHealAmounts.size();)
    {
        auto medkit = std::make_unique<Medkit>(
            GameConfig::Medkit::ImagePath,
            pendingMedkitHealAmounts[index]);
        if (!player.addItem(std::move(medkit)))
        {
            break;
        }
        pendingMedkitHealAmounts.erase(
            pendingMedkitHealAmounts.begin() +
            static_cast<std::ptrdiff_t>(index));
    }
}

void ShopSystem::applyUpgrades(
    Player& player,
    LevelEra activeEra,
    LevelEra lastPlayedEra,
    int lastPlayedLevelNumber) const
{
    player.getInventory().setWeaponOrder(weaponInventoryOrder);
    player.applyShopUpgrades(shopUpgradeLevels, weaponUpgradeLevels);
    player.applyEquipmentLevel(
        levelEraToEquipmentEra(lastPlayedEra),
        lastPlayedLevelNumber);

    const ShopUpgradeCatalog& catalog = getCatalog();
    const auto category = catalog.find(ShopUpgradeIds::Weapons);
    if (category == catalog.end())
    {
        return;
    }

    for (const std::string& weaponId : ownedWeaponIds)
    {
        const auto entry = category->second.find(weaponId);
        if (entry == category->second.end() ||
            getUpgradeLevel(ShopUpgradeIds::Weapons, weaponId) == 0 ||
            player.hasWeapon(weaponId))
        {
            continue;
        }

        auto weapon = ItemFactory::createWeapon(weaponId, entry->second);
        if (!player.addItem(std::move(weapon)))
        {
            break;
        }
    }

    const auto meleeCategory = catalog.find(ShopUpgradeIds::MeleeWeapons);
    if (meleeCategory != catalog.end())
    {
        for (const auto& entry : meleeCategory->second)
        {
            if (!entry.second.unlocksMeleeWeapon ||
                getUpgradeLevel(ShopUpgradeIds::MeleeWeapons, entry.first) == 0 ||
                player.hasMeleeWeapon(entry.first))
            {
                continue;
            }

            std::unique_ptr<Item> meleeWeapon =
                ItemFactory::createMeleeWeapon(entry.first);
            if (meleeWeapon != nullptr)
            {
                player.addItem(std::move(meleeWeapon));
            }
        }
    }

    const auto equipmentCategory = catalog.find(ShopUpgradeIds::Equipment);
    if (equipmentCategory != catalog.end())
    {
        for (const auto& entry : equipmentCategory->second)
        {
            if (entry.second.equipmentKind == ShopEquipmentKind::None ||
                getUpgradeLevel(
                    ShopUpgradeIds::Equipment,
                    entry.first) == 0 ||
                player.hasGrantedEquipment(entry.first))
            {
                continue;
            }

            bool alreadyOwned = false;
            for (const std::unique_ptr<Item>& item :
                 player.getInventory().getItems())
            {
                const auto* equipment =
                    dynamic_cast<const DefensiveEquipmentItem*>(item.get());
                if (equipment != nullptr &&
                    equipment->getEquipmentId() == entry.first)
                {
                    alreadyOwned = true;
                    break;
                }
            }

            if (!alreadyOwned)
            {
                if (player.addItem(createDefensiveEquipmentItem(
                        entry.first,
                        entry.second)))
                {
                    player.markEquipmentGranted(entry.first);
                }
            }
            else
            {
                player.markEquipmentGranted(entry.first);
            }
        }
    }

    for (const std::unique_ptr<Item>& item : player.getInventory().getItems())
    {
        auto* meleeWeapon = dynamic_cast<MeleeWeaponItem*>(item.get());
        if (meleeWeapon == nullptr)
        {
            continue;
        }

        const bool matchingEra =
            (activeEra == LevelEra::Past &&
             meleeWeapon->hasEraAffinity(MeleeEraAffinity::Past)) ||
            (activeEra == LevelEra::Present &&
             meleeWeapon->hasEraAffinity(MeleeEraAffinity::Present)) ||
            (activeEra == LevelEra::Future &&
             meleeWeapon->hasEraAffinity(MeleeEraAffinity::Future));
        meleeWeapon->setEraBonusActive(matchingEra);
    }
    player.getInventory().refreshPriorities();
    player.applyEquipmentLevel(
        levelEraToEquipmentEra(lastPlayedEra),
        lastPlayedLevelNumber);
}

const std::vector<std::string>& ShopSystem::getOwnedWeaponIds() const
{
    return ownedWeaponIds;
}

bool ShopSystem::ownsWeapon(const std::string& weaponId) const
{
    return std::find(
               ownedWeaponIds.begin(),
               ownedWeaponIds.end(),
               weaponId) != ownedWeaponIds.end();
}

bool ShopSystem::addOwnedWeapon(const std::string& weaponId)
{
    if (getUpgradeLevel(ShopUpgradeIds::Weapons, weaponId) == 0 ||
        ownsWeapon(weaponId))
    {
        return false;
    }

    ownedWeaponIds.push_back(weaponId);
    return true;
}

std::string ShopSystem::getTopOwnedWeaponIdExcept(
    const std::string& excludedWeaponId) const
{
    const ShopUpgradeCatalog& catalog = getCatalog();
    const auto category = catalog.find(ShopUpgradeIds::Weapons);
    if (category == catalog.end())
    {
        return {};
    }

    std::string bestWeaponId;
    int bestPriority = 0;
    for (const std::string& weaponId : ownedWeaponIds)
    {
        if (weaponId == excludedWeaponId)
        {
            continue;
        }

        const auto definition = category->second.find(weaponId);
        if (definition == category->second.end())
        {
            continue;
        }

        int priority = 0;
        if (weaponInventoryOrder == WeaponInventoryOrder::Ammunition)
        {
            priority = definition->second.magazineCapacity +
                getWeaponUpgradeLevel(
                    weaponId,
                    ShopUpgradeIds::MagazineCapacity) * 5;
        }
        else
        {
            priority = static_cast<int>(definition->second.weaponDamage) +
                getWeaponUpgradeLevel(
                    weaponId,
                    ShopUpgradeIds::WeaponDamage) * 5;
        }

        if (bestWeaponId.empty() || priority > bestPriority)
        {
            bestWeaponId = weaponId;
            bestPriority = priority;
        }
    }
    return bestWeaponId;
}

WeaponInventoryOrder ShopSystem::getWeaponInventoryOrder() const
{
    return weaponInventoryOrder;
}

void ShopSystem::setWeaponInventoryOrder(WeaponInventoryOrder order)
{
    weaponInventoryOrder = order;
}

void ShopSystem::reset()
{
    accumulatedCoins = 0;
    pendingMedkitHealAmounts.clear();
    ownedWeaponIds.clear();
    weaponInventoryOrder = WeaponInventoryOrder::Damage;
    shopUpgradeLevels.clear();
    weaponUpgradeLevels.clear();
}

void ShopSystem::writeSaveData(SaveData& data) const
{
    data.accumulatedCoins = accumulatedCoins;
    data.weaponInventoryOrder = static_cast<int>(weaponInventoryOrder);
    data.hasOwnedWeaponData = true;
    for (const std::string& weaponId : ownedWeaponIds)
    {
        data.ownedWeaponIds.append(weaponId);
    }
    data.shopUpgradeLevels = shopUpgradeLevels;
    data.weaponUpgradeLevels = weaponUpgradeLevels;
    for (const int healAmount : pendingMedkitHealAmounts)
    {
        data.pendingMedkitHealAmounts.append(healAmount);
    }
}

void ShopSystem::readSaveData(const SaveData& data)
{
    accumulatedCoins = data.accumulatedCoins;
    pendingMedkitHealAmounts.clear();
    for (std::size_t index = 0;
         index < data.pendingMedkitHealAmounts.size();
         ++index)
    {
        pendingMedkitHealAmounts.push_back(
            data.pendingMedkitHealAmounts[index]);
    }
    shopUpgradeLevels = data.shopUpgradeLevels;
    weaponUpgradeLevels = data.weaponUpgradeLevels;
    ownedWeaponIds.clear();
    weaponInventoryOrder =
        data.weaponInventoryOrder ==
                static_cast<int>(WeaponInventoryOrder::Ammunition)
            ? WeaponInventoryOrder::Ammunition
            : WeaponInventoryOrder::Damage;

    if (data.hasOwnedWeaponData)
    {
        for (std::size_t index = 0; index < data.ownedWeaponIds.size(); ++index)
        {
            const std::string& weaponId = data.ownedWeaponIds[index];
            if (getUpgradeLevel(ShopUpgradeIds::Weapons, weaponId) > 0 &&
                std::find(
                    ownedWeaponIds.begin(),
                    ownedWeaponIds.end(),
                    weaponId) == ownedWeaponIds.end())
            {
                ownedWeaponIds.push_back(weaponId);
            }
        }
        return;
    }

    const char* legacyWeaponIds[] = {
        ShopUpgradeIds::Pistol,
        ShopUpgradeIds::Rifle,
        ShopUpgradeIds::Shotgun,
        ShopUpgradeIds::MachineGun
    };
    for (const char* weaponId : legacyWeaponIds)
    {
        if (getUpgradeLevel(ShopUpgradeIds::Weapons, weaponId) > 0)
        {
            ownedWeaponIds.emplace_back(weaponId);
        }
    }
}
}
