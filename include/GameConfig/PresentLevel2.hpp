#pragma once

#include "Shared.hpp"

#include <cstddef>

namespace GameConfig
{
namespace PresentLevel2
{
inline constexpr char BackgroundPath[] =
    "assets/level_maduro/ciudad_nocturna.png";
inline constexpr float MapImageWidth = 6400.f;
inline constexpr float MapImageHeight = 704.f;
inline constexpr float WalkableMinimumMapY = 479.f;
inline constexpr float WalkableMaximumMapY = 702.f;
inline constexpr float PlayerStartMapX = 200.f;
inline constexpr float PlayerStartMapY = 560.f;
inline constexpr float PlayerVisualScale = 2.f;

inline constexpr float PlayerHurtboxWidth =
    64.f * PlayerVisualScale * 0.55f;
inline constexpr float PlayerHurtboxHeight =
    64.f * PlayerVisualScale * 0.80f;
inline constexpr int PlayerMaximumHealth = 28;
inline constexpr float PlayerMeleeDamage = 92.f;
inline constexpr float PlayerMeleeCooldown = 0.42f;

inline constexpr float BusMinimumMapX = 752.2f;
inline constexpr float BusMaximumMapX = 1306.4f;
inline constexpr float BusMinimumMapY = 488.f;
inline constexpr float BusMaximumMapY = 636.f;
inline constexpr bool BusBlocksMovement = true;
inline constexpr bool BusBlocksProjectiles = false;

inline constexpr char SniperSpritePath[] =
    "assets/level_maduro/francotirador_disparando_320x64.png";
inline constexpr float SniperMapX = 1040.f;
inline constexpr float SniperMapY = 395.f;
inline constexpr float SniperFeetOffsetMapY = 64.f;
inline constexpr float SniperVisualScale = 1.4f;
inline constexpr float SniperAnimationFrameDuration = 0.12f;
inline constexpr float SniperInitialShotDelay = 1.2f;
inline constexpr float SniperShotInterval = 2.1f;
inline constexpr float SniperMuzzleOffsetY = -38.f;
inline constexpr int SniperHealth = 260;
inline constexpr float SniperRegularProjectileSpeed = 690.f;
inline constexpr float SniperRegularProjectileRadius = 5.5f;
inline constexpr int SniperRegularProjectileDamage = 9;
inline const sf::Color SniperRegularProjectileColor{255, 225, 95};
inline constexpr float SniperHomingProjectileSpeed = 540.f;
inline constexpr float SniperHomingProjectileRadius = 8.f;
inline constexpr int SniperHomingProjectileDamage = 16;
inline const sf::Color SniperHomingProjectileColor{255, 75, 120};

inline constexpr float TankFirstActivationMapX = 1080.f;
inline constexpr float TankFirstSpawnMapX = 1520.f;
inline constexpr float TankPairActivationMapX = 3350.f;
inline constexpr float TankSecondSpawnMapX = 3950.f;
inline constexpr float TankExtraSpawnMapX = 4300.f;
inline constexpr float TankSpawnMapY = 620.f;
inline constexpr float TankReinforcementDelay = 1.8f;
inline constexpr char TankDataPath[] = "data/tank.json";

inline constexpr char RocketLauncherSpritePath[] =
    "assets/arma_escopeta.png";
inline constexpr char RocketLauncherFallbackSpritePath[] =
    "assets/armas/arma_escopeta.png";
inline constexpr int RocketLauncherPrimaryFrameWidth = 64;
inline constexpr int RocketLauncherPrimaryFrameHeight = 64;
inline constexpr float RocketLauncherPrimaryVisualScale = 1.5f;
inline constexpr int RocketLauncherFallbackFrameWidth = 496;
inline constexpr int RocketLauncherFallbackFrameHeight = 128;
inline constexpr float RocketLauncherFallbackVisualScale = 0.22f;
inline constexpr float RocketLauncherDamage = 400.f;
inline constexpr int RocketLauncherMagazineCapacity = 2;
inline constexpr float RocketLauncherFireInterval = 1.15f;
inline constexpr float RocketLauncherReloadDuration = 1.65f;
inline constexpr int RocketLauncherDropChancePercent = 6;

inline constexpr int MedkitDropChancePercent = 22;
inline constexpr int WeaponDropChancePercent = 16;
inline constexpr float StarterWeaponOffsetMapX = 85.f;

inline constexpr float BossMapX = MapImageWidth - 360.f;
inline constexpr float BossMapY = 595.f;
inline constexpr float BossTriggerDistance = 1380.f;
inline constexpr float BossShieldRingRadiusMapX = 122.f;
inline constexpr float BossShieldRingRadiusMapY = 56.f;
inline constexpr std::size_t BossShieldFormationSlots = 6;
inline constexpr float ShieldGuardProjectileSpeed = 680.f;
inline constexpr float ShieldGuardProjectileRadius = 6.f;
inline const sf::Color ShieldGuardProjectileColor{255, 220, 90};
inline constexpr float BossProjectileSpeed = 720.f;
inline constexpr float BossProjectileRadius = 7.f;
inline const sf::Color BossProjectileColor{255, 70, 115};

inline constexpr float PlayerProjectileSpawnOffsetX = 36.f;
inline constexpr float PlayerProjectileSpawnOffsetY = -44.f;
inline constexpr float PlayerProjectileSpeed = 950.f;
inline const sf::Color PlayerProjectileColor{255, 225, 100};
inline constexpr float EquippedWeaponFacingOffset = 22.f;
inline constexpr float EquippedWeaponHeightOffset = -38.f;

inline constexpr float InitialAmbushCenterOffsetMapX = 240.f;
inline constexpr std::size_t InitialAmbushGuardCount = 5;
inline constexpr float MaximumDeltaTime = 0.05f;
}
}
