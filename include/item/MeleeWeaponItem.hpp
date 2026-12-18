#pragma once

#include "include/ShopUpgrade.hpp"
#include "include/item/Item.hpp"

class MeleeWeaponItem : public Item
{
public:
    MeleeWeaponItem(
        const std::string& weaponId,
        int damage,
        float range,
        int frameWidth = 32,
        int frameHeight = 16);

    void use() override;
    int getMeleeDamage() const;
    float getMeleeRange() const;
    float getMaximumDurability() const;
    float getDurabilityFraction() const;
    const std::string& getMeleeWeaponId() const;

private:
    std::string weaponId;
    float meleeRange;
    float maximumDurability;
};
