#pragma once
#include "item/Item.hpp"
#include "GameConfig.hpp"
#include <string>

class Weapon : public Item
{
public:
    explicit Weapon(
        const std::string& imagePath = GameConfig::Weapon::Mp40ImagePath,
        int frameWidth = GameConfig::Weapon::Mp40ImageWidth,
        int frameHeight = GameConfig::Weapon::Mp40ImageHeight,
        float visualScale = GameConfig::Weapon::Mp40VisualScale,
        const std::string& weaponId = "mp40",
        float damage = GameConfig::Weapon::Damage,
        int magazineCapacity = GameConfig::Weapon::MagazineCapacity,
        float fireInterval = GameConfig::Weapon::FireInterval,
        float rangeMultiplier = 1.f);

    void use() override;
    bool isEquipped() const;
    void setEquipped(bool equipped);
    void updateFireCooldown(float deltaTime);
    void applyUpgrades(
        int damageBonus,
        float fireRateMultiplier,
        int magazineCapacityBonus,
        float rangeMultiplier);
    bool tryFire();
    int getAmmo() const;
    void setAmmo(int ammo);
    float getRangeMultiplier() const;
    const std::string& getWeaponId() const;

private:
    bool equipped = false;
    int ammo = GameConfig::Weapon::MagazineCapacity;
    int magazineCapacity = GameConfig::Weapon::MagazineCapacity;
    int baseMagazineCapacity = GameConfig::Weapon::MagazineCapacity;
    float fireInterval = GameConfig::Weapon::FireInterval;
    float baseFireInterval = GameConfig::Weapon::FireInterval;
    float rangeMultiplier = 1.f;
    float baseDamage = GameConfig::Weapon::Damage;
    float baseRangeMultiplier = 1.f;
    std::string weaponId = "mp40";
    float fireCooldownRemaining = 0.f;
};
