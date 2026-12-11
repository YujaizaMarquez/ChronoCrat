#include "include/item/ItemFactory.hpp"
#include "include/item/AxeItem.hpp"
#include "include/item/BoneItem.hpp"
#include "include/item/KnifeItem.hpp"
#include "include/item/SwordItem.hpp"
#include "include/item/Weapon.hpp"
#include <stdexcept>

std::unique_ptr<Weapon> ItemFactory::createWeapon(
    const std::string& weaponId,
    const ShopUpgradeDefinition& definition)
{
    return std::make_unique<Weapon>(
        definition.imagePath,
        definition.frameWidth,
        definition.frameHeight,
        definition.visualScale,
        weaponId,
        definition.weaponDamage,
        definition.magazineCapacity,
        definition.fireInterval,
        definition.rangeMultiplier);
}

std::unique_ptr<Item> ItemFactory::createMeleeWeapon(
    const std::string& weaponId)
{
    if (weaponId == ShopUpgradeIds::Bone)
    {
        return std::make_unique<BoneItem>();
    }
    if (weaponId == ShopUpgradeIds::Knife)
    {
        return std::make_unique<KnifeItem>();
    }
    if (weaponId == ShopUpgradeIds::Sword)
    {
        return std::make_unique<SwordItem>();
    }
    if (weaponId == ShopUpgradeIds::Axe)
    {
        return std::make_unique<AxeItem>();
    }

    throw std::invalid_argument(
        "Tipo de arma melee no registrado: " + weaponId);
}
