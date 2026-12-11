#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>

enum class MeleeEraAffinity
{
    Past,
    Present,
    Future
};

enum class EquipmentEra
{
    None,
    Past,
    Present,
    Future
};

enum class ShopEquipmentKind
{
    None,
    WoodShield,
    MetalShield,
    Mask,
    Armor
};

struct ShopUpgradeDefinition
{
    std::string name;
    std::string description;
    std::string imagePath;
    std::uint64_t basePrice;
    std::uint64_t priceIncrease;
    int maximumLevel;
    bool unlocksWeapon = false;
    float weaponDamage = 0.f;
    int magazineCapacity = 0;
    float fireInterval = 0.f;
    float rangeMultiplier = 1.f;
    int frameWidth = 64;
    int frameHeight = 64;
    float visualScale = 1.f;
    bool unlocksMeleeWeapon = false;
    int meleeDamage = 0;
    float meleeRange = 0.f;
    MeleeEraAffinity meleeEraAffinity = MeleeEraAffinity::Past;
    int meleeEraBonusPercent = 50;
    ShopEquipmentKind equipmentKind = ShopEquipmentKind::None;
    float equipmentDurability = 0.f;
    float equipmentDamageReduction = 0.f;
    float equipmentWearMultiplier = 0.5f;
    EquipmentEra equipmentEraAffinity = EquipmentEra::None;
    int equipmentPreferredLevel = 0;
    bool meleeHasPastAffinity = false;
};

using ShopUpgradeCategory =
    std::unordered_map<std::string, ShopUpgradeDefinition>;
using ShopUpgradeCatalog =
    std::unordered_map<std::string, ShopUpgradeCategory>;
using ShopUpgradeLevels =
    std::unordered_map<std::string, std::unordered_map<std::string, int>>;
using WeaponUpgradeLevels =
    std::unordered_map<std::string, std::unordered_map<std::string, int>>;

namespace ShopUpgradeIds
{
inline constexpr char Weapons[] = "ARMAS";
inline constexpr char MeleeWeapons[] = "MELEE";
inline constexpr char Equipment[] = "EQUIPO";
inline constexpr char Health[] = "SALUD";
inline constexpr char Skills[] = "HABILIDADES";

inline constexpr char Pistol[] = "weapon_pistol";
inline constexpr char Rifle[] = "weapon_rifle";
inline constexpr char Shotgun[] = "weapon_shotgun";
inline constexpr char MachineGun[] = "weapon_machine_gun";
inline constexpr char Bone[] = "melee_bone";
inline constexpr char Knife[] = "melee_knife";
inline constexpr char Sword[] = "melee_sword";
inline constexpr char Axe[] = "melee_axe";
inline constexpr char WoodShield[] = "equipment_wood_shield";
inline constexpr char MetalShield[] = "equipment_metal_shield";
inline constexpr char Mask[] = "equipment_mask";
inline constexpr char Armor[] = "equipment_armor";
inline constexpr char WeaponDamage[] = "weapon_damage";
inline constexpr char FireRate[] = "fire_rate";
inline constexpr char MagazineCapacity[] = "magazine_capacity";
inline constexpr char WeaponRange[] = "weapon_range";
inline constexpr char MaximumHealth[] = "maximum_health";
inline constexpr char Medkit[] = "medkit";
inline constexpr char DamageResistance[] = "damage_resistance";
inline constexpr char TemporaryShield[] = "temporary_shield";
inline constexpr char MovementSpeed[] = "movement_speed";
inline constexpr char AttackCooldown[] = "attack_cooldown";
inline constexpr char SpecialDuration[] = "special_duration";
inline constexpr char HazardResistance[] = "hazard_resistance";
}
