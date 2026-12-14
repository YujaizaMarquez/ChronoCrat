#pragma once

#include "Shared.hpp"

namespace GameConfig
{


namespace PastLevel2
{
struct ArenaLayout
{
    float minimumMapX;
    float maximumMapX;
    float spawnMinimumMapX;
    float spawnMaximumMapX;
    std::size_t meleeCount;
    std::size_t spearCount;
};

inline constexpr char BackgroundPath[] =
    "assets/era1/prehistoria/prehistoria.png";
inline constexpr char MeleeDataPath[] = "data/cavernicola_melee.json";
inline constexpr char SpearDataPath[] = "data/cavernicola_lancero.json";
inline constexpr char DinosaurDataPath[] = "data/dinosaurio.json";
inline constexpr float MapImageWidth = 6400.f;
inline constexpr float MapImageHeight = 704.f;
inline constexpr float PlayerStartMapX = 150.f;
inline constexpr float PlayerStartMapY = 560.f;
inline constexpr float PlayerVisualScale = 2.5f;
inline constexpr float WalkableMinimumMapY = 520.f;
inline constexpr float WalkableMaximumMapY = 680.f;
inline constexpr float BodyHalfWidth = 28.f;
inline constexpr float BodyHeight = 36.f;
inline constexpr float EnemyMinimumSpawnMapY = 540.f;
inline constexpr float EnemyMaximumSpawnMapY = 640.f;
inline constexpr float EnemyEntryOffsetMapX = 180.f;
inline constexpr float EnemyEntryArrivalDistance = 10.f;
inline constexpr float EnemyVisualScale = 3.0f;
inline constexpr float DinosaurVisualScale = 2.0f;
inline constexpr ArenaLayout FirstArena{700.f, 1900.f, 1000.f, 1550.f, 3, 1};
inline constexpr ArenaLayout SecondArena{2300.f, 3650.f, 2700.f, 3200.f, 2, 2};
inline constexpr ArenaLayout ThirdArena{4100.f, 5850.f, 4650.f, 5300.f, 3, 2};
inline constexpr float DinosaurEncounterTriggerMapX = 5200.f;
inline constexpr float DinosaurArenaMinimumMapX = 5150.f;
inline constexpr float DinosaurArenaMaximumMapX = 5850.f;
inline constexpr std::array<MapPoint, 2> DinosaurPositions{{
    {5360.f, 560.f}, {5525.f, 600.f}
}};
inline constexpr float DinosaurDetectionRange = 1800.f;
inline constexpr float DinosaurAttackRange = 115.f;
inline constexpr int DinosaurAttackDamage = 24;
inline constexpr float DinosaurAttackCooldown = 1.3f;
inline constexpr int DinosaurExperienceReward = 70;
inline constexpr float DinosaurRetreatDuration = 1.1f;
inline constexpr float DinosaurRetreatSpeedMultiplier = 1.8f;
inline constexpr float WestCaveSpawnTriggerMapX = 250.f;
inline constexpr std::array<MapPoint, 2> WestCaveEnemyPositions{{
    {360.f, 520.f}, {800.f, 520.f}
}};
inline constexpr float TentCampSpawnTriggerMapX = 1050.f;
inline constexpr std::array<MapPoint, 2> TentCampEnemyPositions{{
    {1120.f, 560.f}, {1390.f, 560.f}
}};
inline constexpr float EastCaveSpawnTriggerMapX = 3950.f;
inline constexpr std::array<MapPoint, 2> EastCaveEnemyPositions{{
    {5805.f, 520.f}, {6255.f, 520.f}
}};

inline constexpr float MeleeDetectionRange = 1400.f;
inline constexpr float MeleeAttackRange = 115.f;
inline constexpr int MeleeAttackDamage = 18;
inline constexpr float MeleeAttackCooldown = 0.9f;
inline constexpr int MeleeExperienceReward = 35;
inline constexpr int MeleeFrenzyThresholdPercent = 30;
inline constexpr int MeleeFrenzyDamage = 28;
inline constexpr float MeleeFrenzyAttackCooldown = 0.55f;
inline constexpr float MeleeFrenzyChaseMultiplier = 1.3f;
inline constexpr float MeleeLungeRange = 1000.f;
inline constexpr float MeleeRetreatDistance = 220.f;
inline constexpr float MeleeRetreatMaximumDuration = 1.1f;
inline constexpr float MeleeRetreatSpeedMultiplier = 1.35f;
inline constexpr float MeleeLungeDuration = 0.45f;
inline constexpr float MeleeLungeSpeedMultiplier = 3.f;
inline constexpr float MeleeLungeCooldown = 2.2f;
inline constexpr float CampfireMapX = 900.f;
inline constexpr float CampfireMapY = 550.f;
inline constexpr float CampfireVisualOffsetMapY = -28.f;
inline constexpr float CampfireDamageRadius = 56.f;
inline constexpr int CampfireDamage = 8;
inline constexpr float CampfireDamageInterval = 0.8f;
inline constexpr float BoneSpawnOffsetX = 64.f;
inline constexpr float BonePickupRadius = 84.f;
inline constexpr float EquippedWeaponFacingOffset = 18.f;
inline constexpr float EquippedWeaponHeightOffset = -58.f;
inline constexpr float PlayerBulletSpawnOffsetX = 38.f;
inline constexpr float PlayerBulletSpawnOffsetY = -74.f;
inline constexpr float PlayerBulletSpeed = 700.f;
inline const sf::Color PlayerBulletColor(250, 210, 80);

inline constexpr float SpearDetectionRange = 1800.f;
inline constexpr int SpearAttackDamage = 14;
inline constexpr float SpearAttackCooldown = 1.5f;
inline constexpr int SpearExperienceReward = 45;
inline constexpr float SpearPreferredDistance = 620.f;
inline constexpr float SpearMinimumDistance = 340.f;
inline constexpr float SpearLaneTolerance = 24.f;
inline constexpr float SpearProjectileSpeed = 560.f;
inline constexpr float SpearProjectileLifetime = 3.f;
inline constexpr float SpearProjectileRadius = 8.f;
inline constexpr float SpearMuzzleOffset = 36.f;
inline constexpr float SpearMuzzleHeight = 54.f;
inline constexpr float SpearVisualLength = 68.f;
inline constexpr float SpearFleeSpeedMultiplier = 1.2f;
inline constexpr std::array<CollisionObstacle, 5> CollisionObstacles{{
    {{0.f, 500.f, 300.f, 4.f}, true, false},
    {{430.f, 500.f, 320.f, 4.f}, true, false},
    {{850.f, 500.f, 4890.f, 4.f}, true, false},
    {{5870.f, 500.f, 320.f, 4.f}, true, false},
    {{6320.f, 500.f, 80.f, 4.f}, true, false}
}};
inline constexpr float HealthBarWidth = 220.f;
inline constexpr float HealthBarHeight = 18.f;
inline constexpr float HealthBarMargin = 20.f;
inline const sf::Color HealthBarBackground(30, 30, 30, 220);
inline const sf::Color PlayerHealthBarColor(55, 190, 85);
}}
