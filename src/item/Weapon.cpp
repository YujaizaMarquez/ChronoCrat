#include "item/Weapon.hpp"
#include <algorithm>
#include <stdexcept>

Weapon::Weapon(
    const std::string& imagePath,
    int frameWidth,
    int frameHeight,
    float visualScale,
    const std::string& weaponId,
    float damage,
    int magazineCapacity,
    float fireInterval,
    float rangeMultiplier)
    : Item(
          ItemType::Weapon,
          GameConfig::Weapon::Durability,
          damage,
          frameWidth,
          frameHeight)
{
    this->weaponId = weaponId;
    baseDamage = damage;
    baseMagazineCapacity = std::max(1, magazineCapacity);
    this->magazineCapacity = baseMagazineCapacity;
    ammo = baseMagazineCapacity;
    baseFireInterval = std::max(0.01f, fireInterval);
    this->fireInterval = baseFireInterval;
    baseRangeMultiplier = std::max(0.1f, rangeMultiplier);
    this->rangeMultiplier = baseRangeMultiplier;

    if (!loadSpriteSheet(imagePath, true))
    {
        throw std::runtime_error("No se pudo cargar la imagen del arma: " + imagePath);
    }

    setVisualScale(visualScale);
}

void Weapon::use()
{
    equipped = true;
}

bool Weapon::isEquipped() const
{
    return equipped;
}

void Weapon::setEquipped(bool isEquipped)
{
    equipped = isEquipped;
}

void Weapon::updateFireCooldown(float deltaTime)
{
    fireCooldownRemaining =
        std::max(0.f, fireCooldownRemaining - std::max(0.f, deltaTime));
}

void Weapon::applyUpgrades(
    int damageBonus,
    float fireRateMultiplier,
    int magazineCapacityBonus,
    float newRangeMultiplier)
{
    setDamage(baseDamage + static_cast<float>(damageBonus));
    fireInterval = baseFireInterval * std::max(0.1f, fireRateMultiplier);
    rangeMultiplier = baseRangeMultiplier * std::max(1.f, newRangeMultiplier);

    const int newCapacity =
        baseMagazineCapacity +
        std::max(0, magazineCapacityBonus);
    if (newCapacity > magazineCapacity)
    {
        ammo = std::min(newCapacity, ammo + newCapacity - magazineCapacity);
    }
    magazineCapacity = newCapacity;
    ammo = std::min(ammo, magazineCapacity);
}

bool Weapon::tryFire()
{
    if (!equipped || ammo <= 0 || fireCooldownRemaining > 0.f)
    {
        return false;
    }

    --ammo;
    fireCooldownRemaining = fireInterval;
    return true;
}

int Weapon::getAmmo() const
{
    return ammo;
}

void Weapon::setAmmo(int ammo)
{
    this->ammo = std::clamp(ammo, 0, magazineCapacity);
}

float Weapon::getRangeMultiplier() const
{
    return rangeMultiplier;
}

const std::string& Weapon::getWeaponId() const
{
    return weaponId;
}
