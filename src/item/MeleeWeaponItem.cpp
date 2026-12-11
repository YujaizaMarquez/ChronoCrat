#include "include/item/MeleeWeaponItem.hpp"
#include <algorithm>
#include <cmath>

MeleeWeaponItem::MeleeWeaponItem(
    const std::string& weaponId,
    int damage,
    float range,
    MeleeEraAffinity eraAffinity,
    int eraBonusPercent,
    int frameWidth,
    int frameHeight,
    bool hasPastAffinity)
    : Item(ItemType::MeleeWeapon, 0.f, static_cast<float>(damage),
           frameWidth, frameHeight),
      weaponId(weaponId),
      baseDamage(std::max(0, damage)),
      meleeRange(std::max(0.f, range)),
      eraAffinity(eraAffinity),
      eraBonusPercent(std::max(0, eraBonusPercent)),
      hasPastAffinity(hasPastAffinity)
{
}

void MeleeWeaponItem::use()
{
}

int MeleeWeaponItem::getMeleeDamage() const
{
    return static_cast<int>(std::lround(getDamage()));
}

float MeleeWeaponItem::getMeleeRange() const
{
    return meleeRange;
}

const std::string& MeleeWeaponItem::getMeleeWeaponId() const
{
    return weaponId;
}

MeleeEraAffinity MeleeWeaponItem::getEraAffinity() const
{
    return eraAffinity;
}

bool MeleeWeaponItem::hasEraAffinity(MeleeEraAffinity affinity) const
{
    return eraAffinity == affinity ||
           (affinity == MeleeEraAffinity::Past && hasPastAffinity);
}

int MeleeWeaponItem::getEraBonusPercent() const
{
    return eraBonusPercent;
}

void MeleeWeaponItem::setEraBonusActive(bool active)
{
    const float multiplier = active
        ? 1.f + static_cast<float>(eraBonusPercent) / 100.f
        : 1.f;
    setDamage(static_cast<float>(baseDamage) * multiplier);
}
