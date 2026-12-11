#pragma once

#include "ShopUpgrade.hpp"
#include "item/Item.hpp"
#include <memory>
#include <string>

class Weapon;

class ItemFactory
{
public:
    static std::unique_ptr<Weapon> createWeapon(
        const std::string& weaponId,
        const ShopUpgradeDefinition& definition);
    static std::unique_ptr<Item> createMeleeWeapon(
        const std::string& weaponId);
};
