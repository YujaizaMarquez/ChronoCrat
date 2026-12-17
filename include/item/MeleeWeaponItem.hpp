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
        MeleeEraAffinity eraAffinity,
        int eraBonusPercent,
        int frameWidth = 32,
        int frameHeight = 16,
        bool hasPastAffinity = false);

    void use() override;
    int getMeleeDamage() const;
    float getMeleeRange() const;
    float getMaximumDurability() const;
    float getDurabilityFraction() const;
    const std::string& getMeleeWeaponId() const;
    MeleeEraAffinity getEraAffinity() const;
    bool hasEraAffinity(MeleeEraAffinity affinity) const;
    int getEraBonusPercent() const;
    void setEraBonusActive(bool active);

private:
    std::string weaponId;
    int baseDamage;
    float meleeRange;
    MeleeEraAffinity eraAffinity;
    int eraBonusPercent;
    bool hasPastAffinity;
    float maximumDurability;
};
