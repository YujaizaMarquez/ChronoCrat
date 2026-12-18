#include "include/item/MeleeWeaponItem.hpp"
#include <algorithm>
#include <cmath>

MeleeWeaponItem::MeleeWeaponItem(
    const std::string& weaponId,
    int damage,
    float range,
    int frameWidth,
    int frameHeight)
    : Item(
          ItemType::MeleeWeapon,
          GameConfig::MeleeWeapon::MaximumDurability,
          static_cast<float>(damage),
          frameWidth,
          frameHeight),
      weaponId(weaponId),
      meleeRange(std::max(0.f, range)),
      maximumDurability(GameConfig::MeleeWeapon::MaximumDurability)
{
}

void MeleeWeaponItem::use()
{
    durability = std::max(
        0.f,
        durability - GameConfig::MeleeWeapon::DurabilityPerUse);
}

int MeleeWeaponItem::getMeleeDamage() const
{
    return static_cast<int>(std::lround(getDamage()));
}

float MeleeWeaponItem::getMeleeRange() const
{
    return meleeRange;
}

float MeleeWeaponItem::getMaximumDurability() const
{
    return maximumDurability;
}

float MeleeWeaponItem::getDurabilityFraction() const
{
    return std::clamp(durability / maximumDurability, 0.f, 1.f);
}

const std::string& MeleeWeaponItem::getMeleeWeaponId() const
{
    return weaponId;
}
