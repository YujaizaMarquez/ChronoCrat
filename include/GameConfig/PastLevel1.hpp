#pragma once

#include "Shared.hpp"

namespace GameConfig
{


namespace Level1
{
struct ArenaLayout
{
    float minimumMapX;
    float maximumMapX;
    float spawnMinimumMapX;
    float spawnMaximumMapX;
    float spawnMinimumMapY;
    float spawnMaximumMapY;
    std::size_t soldierCount;
};

inline constexpr char BackgroundPath[] = "assets/era1/guerra/germany1945.png";
inline constexpr float MapImageWidth = 6400.f;
inline constexpr float MapImageHeight = 704.f;
inline constexpr float PlayerStartMapX = 150.f;
inline constexpr float PlayerStartMapY = 500.f;
inline constexpr float PlayerVisualScale = 2.5f;
inline constexpr float EnemyVisualScale = 2.5f;
inline constexpr int PlayerAttackDamage = 35;
inline constexpr float PlayerAttackRange = 130.f;
inline constexpr float PlayerAttackCooldown = 0.45f;
inline constexpr float WeaponSpawnOffsetX = 60.f;
inline constexpr float WeaponSpawnOffsetY = -8.f;
inline constexpr float SecondWeaponSpawnMapX = 1700.f;
inline constexpr float SecondWeaponSpawnMapY = 520.f;
inline constexpr float WeaponPickupRadius = 80.f;
inline constexpr float EquippedWeaponFacingOffset = 18.f;
inline constexpr float EquippedWeaponHeightOffset = -58.f;

inline constexpr float WalkableMinimumMapY = 400.f;
inline constexpr float WalkableMaximumMapY = 680.f;
inline constexpr float EnemyEntryOffsetMapX = 120.f;
inline constexpr float FirstWaveEntryOffsetMapX = 300.f;
inline constexpr float EnemyEntryArrivalDistance = 8.f;
inline constexpr ArenaLayout FirstArena{
    300.f, 1650.f, 700.f, 1050.f, 600.f, 620.f, 5};
inline constexpr ArenaLayout SecondArena{
    1800.f, 2950.f, 2540.f, 2630.f, 600.f, 620.f, 5};
inline constexpr ArenaLayout ThirdArena{
    3100.f, 4250.f, 3150.f, 3550.f, 510.f, 550.f, 5};
inline constexpr float LooseEnemyTriggerMapX = 650.f;
inline constexpr std::array<MapPoint, 12> LooseEnemyPositions{{
    {1120.f, 600.f}, {1210.f, 620.f},
    {1760.f, 600.f}, {1840.f, 620.f},
    {3090.f, 600.f}, {3180.f, 620.f},
    {3820.f, 600.f}, {3900.f, 620.f},
    {4520.f, 600.f}, {4600.f, 620.f},
    {4940.f, 600.f}, {5020.f, 620.f}
}};
inline constexpr float MiniBossTriggerMapX = 5550.f;
inline constexpr float MiniBossMapX = 5900.f;
inline constexpr float MiniBossMapY = 600.f;
inline constexpr float MiniBossArenaMinimumMapX = 5500.f;
inline constexpr float MiniBossArenaMaximumMapX = 6300.f;
inline constexpr int MiniBossHealth = 360;
inline constexpr int MiniBossMeleeDamage = 30;
inline constexpr float MiniBossMeleeCooldown = 0.8f;
inline constexpr int MiniBossRangedDamage = 22;
inline constexpr float MiniBossRangedCooldown = 0.65f;
inline constexpr int MiniBossExperienceReward = 350;
inline constexpr float MiniBossVisualScale = 3.2f;
inline constexpr float BossReinforcementInitialDelay = 3.f;
inline constexpr float BossReinforcementInterval = 8.5f;
inline constexpr std::size_t BossReinforcementWaves = 3;
inline constexpr std::size_t BossReinforcementsPerWave = 2;
inline constexpr float BossReinforcementEntryOffsetMapX = 250.f;
inline constexpr float BattlefieldEffectMinimumMapY = 580.f;
inline constexpr float BackgroundExplosionMinimumInterval = 3.2f;
inline constexpr float BackgroundExplosionMaximumInterval = 6.5f;
inline constexpr float BackgroundExplosionDuration = 1.1f;
inline constexpr float ArtilleryMinimumInterval = 4.5f;
inline constexpr float ArtilleryMaximumInterval = 7.f;
inline constexpr float ArtilleryWarningDuration = 1.15f;
inline constexpr float ArtilleryFallDuration = 0.55f;
inline constexpr float ArtilleryImpactRadius = 86.f;
inline constexpr int ArtilleryImpactDamage = 30;
inline constexpr float ArtilleryFireRadius = 58.f;
inline constexpr float ArtilleryFireDuration = 4.5f;
inline constexpr float ArtilleryFireDamageInterval = 0.8f;
inline constexpr int ArtilleryFireDamage = 5;
inline constexpr float ArtilleryScorchDuration = 18.f;
inline constexpr std::array<MapPoint, 14> CoinPositions{{
    {250.f, 560.f}, {720.f, 620.f}, {1150.f, 540.f}, {1550.f, 620.f},
    {1950.f, 540.f}, {2400.f, 620.f}, {2800.f, 540.f}, {3200.f, 620.f},
    {3650.f, 540.f}, {4100.f, 620.f}, {4600.f, 540.f}, {5100.f, 620.f},
    {5600.f, 540.f}, {6150.f, 620.f}
}};

inline constexpr CollisionObstacle BuildingFrontBoundary{
    {0.f, 460.f, MapImageWidth, 4.f},
    true,
    false
};
inline constexpr std::array<CollisionObstacle, 5> CollisionObstacles{{
    BuildingFrontBoundary,
    {{1130.f, 480.f, 250.f, 82.f}, true, true},
    {{2325.f, 478.f, 325.f, 84.f}, true, true},
    {{2925.f, 480.f, 155.f, 78.f}, true, true},
    {{5180.f, 478.f, 300.f, 86.f}, true, true}
}};

inline constexpr float BodyHalfWidth = 28.f;
inline constexpr float BodyHeight = 36.f;
inline constexpr float PlayerBulletSpawnOffsetX = 38.f;
inline constexpr float PlayerBulletSpawnOffsetY = -74.f;
inline constexpr float PlayerBulletSpeed = 700.f;
inline const sf::Color PlayerBulletColor(250, 210, 80);

inline constexpr float HealthBarWidth = 220.f;
inline constexpr float HealthBarHeight = 18.f;
inline constexpr float HealthBarMargin = 20.f;
inline constexpr float EnemyHealthBarRightOffset = 240.f;
inline const sf::Color HealthBarBackground(30, 30, 30, 220);
inline const sf::Color PlayerHealthBarColor(55, 190, 85);
inline const sf::Color EnemyHealthBarColor(200, 55, 45);

}}
