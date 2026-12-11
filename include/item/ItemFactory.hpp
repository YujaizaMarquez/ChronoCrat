#pragma once

#include "include/ShopUpgrade.hpp"
#include "include/item/Item.hpp"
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
