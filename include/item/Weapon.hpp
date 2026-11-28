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
        float visualScale = GameConfig::Weapon::Mp40VisualScale);

    void use() override;
    bool isEquipped() const;
    void setEquipped(bool equipped);
    void updateFireCooldown(float deltaTime);
    bool tryFire();
    int getAmmo() const;

private:
    bool equipped = false;
    int ammo = GameConfig::Weapon::MagazineCapacity;
    float fireCooldownRemaining = 0.f;
};
