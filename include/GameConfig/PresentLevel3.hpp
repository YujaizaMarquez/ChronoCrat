#pragma once

#include "Shared.hpp"

namespace GameConfig
{


namespace PresentLevel3
{
inline constexpr char BackgroundPath[] =
    "assets/level3_present/mapa_interior_nasa_6400x704.png";
inline constexpr char MoonBackgroundPath[] =
    "assets/level3_present/mapa_luna_2000x704.png";
inline constexpr char RocketSpritePath[] =
    "assets/level3_present/cohete_artemis_despegando_320x128.png";
inline constexpr float MapImageWidth = 6400.f;
inline constexpr float MapImageHeight = 704.f;
inline constexpr float MoonMapImageWidth = 2000.f;
inline constexpr float PlayerStartMapX = 200.f;
inline constexpr float PlayerStartMapY = 620.f;
inline constexpr float MoonPlayerStartMapX = 130.f;
inline constexpr float MoonPlayerStartMapY = 610.f;
inline constexpr float WalkableMinimumMapY = 570.f;
inline constexpr float WalkableMaximumMapY = 680.f;
inline constexpr float MoonWalkableMinimumMapY = 480.f;
inline constexpr float MoonWalkableMaximumMapY = 680.f;
inline constexpr float PlayerVisualScale = 2.5f;
inline constexpr float CollisionBodyHalfWidthMap = 32.f;
inline constexpr float CollisionBodyHeightMap = 64.f;
inline constexpr char GuardWalkSpritePath[] =
    "assets/level3_present/agentes_nasa_caminando_320x64.png";
inline constexpr char GuardAttackSpritePath[] =
    "assets/level3_present/agentes_nasa_atacando_320x64.png";
inline constexpr char GuardDeathSpritePath[] =
    "assets/level3_present/agentes_nasa_muriendo_320x64.png";
inline constexpr std::array<MapPoint, 12> GuardPositions{{
    {850.f, 600.f},
    {1600.f, 625.f},
    {2350.f, 600.f},
    {3100.f, 625.f},
    {3850.f, 600.f},
    {4600.f, 625.f},
    {5350.f, 600.f},
    {6100.f, 625.f},
    {5930.f, 585.f},
    {6000.f, 660.f},
    {6240.f, 585.f},
    {6300.f, 650.f}
}};
inline constexpr std::array<MapPoint, 2> FirstMapWeaponDropPositions{{
    {1400.f, 650.f},
    {3400.f, 650.f}
}};
inline constexpr float GuardDetectionRangeMap = 1800.f;
inline constexpr float GuardRangedAttackRangeMap = 560.f;
inline constexpr float TargetRingRadiusMap = 42.f;
inline constexpr float TargetRingSpeedMap = 300.f;
inline constexpr float TargetRingWarningDuration = 1.1f;
inline constexpr float TargetRingCooldown = 0.8f;
inline constexpr int TargetRingDamage = 22;
inline constexpr float RocketMapX = 6120.f;
inline constexpr float RocketMapY = 660.f;
inline constexpr float RocketVisualScale = 2.f;
inline constexpr float RocketInteractionRadiusMap = 120.f;
inline constexpr float RocketLaunchDuration = 2.2f;
inline constexpr float RocketLaunchSpeedMap = 360.f;
inline constexpr float RocketWeaponDropMapX = 6050.f;
inline constexpr float RocketMedkitDropMapX = 6190.f;
inline constexpr std::array<MapPoint, 5> MoonBubbleVents{{
    {110.f, 620.f},
    {510.f, 620.f},
    {1000.f, 620.f},
    {1520.f, 620.f},
    {1900.f, 620.f}
}};
inline constexpr float MoonBubbleInterval = 2.8f;
inline constexpr float MoonBubbleRiseSpeedMap = 62.f;
inline constexpr float MoonBubbleLifetime = 2.2f;
inline constexpr int MoonBubbleDamage = 9;
inline constexpr float MoonAlienVisualScale = 1.45f;
inline constexpr int MoonAlienHealth = 100;
inline constexpr float MoonAlienSpawnInterval = 5.5f;
inline constexpr float MoonAlienSpawnDistanceMap = 340.f;
inline constexpr std::size_t MoonAlienSpawnCount = 2;
inline constexpr std::size_t MoonAlienMaxActive = 5;
inline constexpr float MoonBossSpawnMapX = 610.f;
inline constexpr float MoonBossSpawnMapY = 620.f;
inline constexpr float MoonBossVisualScale = 4.2f;
inline constexpr int MoonBossHealth = 1500;
inline constexpr float MoonBossChaseSpeedMap = 175.f;
inline constexpr float MoonBossKeepDistanceMap = 240.f;
inline constexpr float MoonBossPhaseTwoHealthFraction = 0.67f;
inline constexpr float MoonBossPhaseThreeHealthFraction = 0.34f;
inline constexpr float MoonBossShotInterval = 1.45f;
inline constexpr float MoonBossShotSpeedMap = 430.f;
inline constexpr float MoonBossShotRadiusMap = 13.f;
inline constexpr int MoonBossShotDamage = 14;
inline constexpr float MoonBossShotLifetime = 4.f;
inline constexpr float MoonBossJumpCooldownPhaseTwo = 2.8f;
inline constexpr float MoonBossJumpCooldownPhaseThree = 2.1f;
inline constexpr float MoonBossJumpDuration = 1.15f;
inline constexpr float MoonBossJumpHeightMap = 240.f;
inline constexpr float MoonBossStompRadiusMap = 165.f;
inline constexpr int MoonBossStompDamage = 32;
inline constexpr float MoonBossEyeRayInterval = 2.3f;
inline constexpr int MoonBossEyeRayDamage = 24;
inline constexpr float MoonBossDeathDuration = 0.85f;
inline constexpr char MoonAlienWalkSpritePath[] =
    "assets/level3_present/extraterrestre_caminando_320x64.png";
inline constexpr char MoonAlienAttackSpritePath[] =
    "assets/level3_present/extraterrestre_atacando_320x64.png";
inline constexpr char MoonAlienDeathSpritePath[] =
    "assets/level3_present/extraterrestre_muriendo_320x64.png";
}}
