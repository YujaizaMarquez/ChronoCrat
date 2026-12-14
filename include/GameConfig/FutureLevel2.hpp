#pragma once

#include "Shared.hpp"

namespace GameConfig
{


namespace FutureLevel2
{
struct ArenaLayout
{
    float minimumMapX;
    float maximumMapX;
    float spawnMinimumMapX;
    float spawnMaximumMapX;
    std::size_t biterCount;
    std::size_t macheteCount;
};

struct MapPoint
{
    float mapX;
    float mapY;
};

inline constexpr char BackgroundPath[] =
    "assets/futuro/mapa_desierto_madmax_6400x704.png";
inline constexpr float MapImageWidth = 6400.f;
inline constexpr float MapImageHeight = 704.f;

inline constexpr float PlayerStartMapX = MapImageWidth * 0.035f;
inline constexpr float PlayerStartMapY = MapImageHeight * 0.870f;
inline constexpr float PlayerVisualScale = 2.5f;
inline constexpr float EnemyVisualScale = 2.5f;
inline constexpr int PlayerAttackDamage = 35;
inline constexpr float PlayerAttackRange = 130.f;
inline constexpr float PlayerAttackCooldown = 0.45f;
inline constexpr float WeaponSpawnOffsetX = 70.f;
inline constexpr float WeaponSpawnOffsetY = -8.f;
inline constexpr float WeaponPickupRadius = 80.f;
inline constexpr float EquippedWeaponFacingOffset = 18.f;
inline constexpr float EquippedWeaponHeightOffset = -58.f;

inline constexpr float WalkableMinimumMapY = 520.f;
inline constexpr float WalkableMaximumMapY = 665.f;
inline constexpr float EnemyMinimumSpawnMapY = MapImageHeight * 0.820f;
inline constexpr float EnemyMaximumSpawnMapY = MapImageHeight * 0.930f;
inline constexpr float EnemyEntryOffsetMapX = 120.f;
inline constexpr float EnemyEntryArrivalDistance = 8.f;
inline constexpr std::array<Rect, 7> VehicleCollisionAreas{{
    {1010.f, 445.f, 310.f, 100.f},
    {2220.f, 440.f, 280.f, 100.f},
    {2790.f, 450.f, 280.f, 90.f},
    {3200.f, 440.f, 350.f, 105.f},
    {4140.f, 435.f, 390.f, 110.f},
    {4900.f, 440.f, 340.f, 100.f},
    {5480.f, 435.f, 370.f, 110.f}
}};

// Posiciones de los huecos de gusanos (ajusta mapX/mapY si quieres alinearlos
// exactamente con algún hoyo pintado en mapa_desierto_madmax_6400x704.png)
inline constexpr std::array<MapPoint, 5> SandWormPositions{{
    {MapImageWidth * 0.198f, MapImageHeight * 0.835f},
    {MapImageWidth * 0.433f, MapImageHeight * 0.860f},
    {MapImageWidth * 0.568f, MapImageHeight * 0.815f},
    {MapImageWidth * 0.684f, MapImageHeight * 0.890f},
    {MapImageWidth * 0.916f, MapImageHeight * 0.912f}
}};

// Gusanos del desierto invencibles
inline constexpr float WormHiddenDuration = 1.85f;
inline constexpr float WormWarningDuration = 0.75f;
inline constexpr float WormEmergeDuration = 0.24f;
inline constexpr float WormHoldDuration = 1.15f;
inline constexpr float WormRetractDuration = 0.36f;
inline constexpr float WormPhaseStagger = 1.25f;

inline constexpr float WormBurrowRadiusXMap = 95.f;
inline constexpr float WormBurrowRadiusYMap = 28.f;
inline constexpr float WormBodyRadiusMap = 72.f;
inline constexpr float WormMaxHeightMap = 285.f;
inline constexpr float WormHitHalfWidthMap = 66.f;
inline constexpr float WormHitHalfDepthMap = 30.f;
inline constexpr int WormPlayerDamage = 18;
inline constexpr float WormDamageCooldown = 0.75f;

// Barriles explosivos (explotan al recibir 2 disparos y dañan en área)
inline constexpr std::array<MapPoint, 4> ExplosiveBarrelPositions{{
    {MapImageWidth * 0.205f, MapImageHeight * 0.900f},
    {MapImageWidth * 0.545f, MapImageHeight * 0.828f},
    {MapImageWidth * 0.815f, MapImageHeight * 0.825f},
    {MapImageWidth * 0.895f, MapImageHeight * 0.915f}
}};
inline constexpr int BarrelMaxHp = 40;
inline constexpr float BarrelHitHalfWidthMap = 22.f;
inline constexpr float BarrelHitHeightMap = 62.f;
inline constexpr float BarrelExplosionRadiusMap = 165.f;
inline constexpr int BarrelEnemyDamage = 95;
inline constexpr int BarrelPlayerDamage = 20;

inline constexpr std::array<GameConfig::MapPoint, 10> CoinPositions{{
    {300.f, 605.f}, {780.f, 575.f}, {1250.f, 635.f}, {1950.f, 585.f},
    {2650.f, 635.f}, {3550.f, 580.f}, {4100.f, 640.f}, {4750.f, 575.f},
    {5650.f, 645.f}, {6180.f, 600.f}
}};


// Sangrado/infección al recibir una mordida (se limpia al usar botiquín con F)
inline constexpr float BleedDuration = 3.2f;
inline constexpr float BleedTickInterval = 0.8f;
inline constexpr int BleedDamagePerTick = 3;

// Drops de enemigos
inline constexpr int MedkitDropChancePercent = 40;
inline constexpr int WeaponDropChancePercent = 18;

// 3 arenas con combinaciones progresivas de mordedores y macheteros
inline constexpr ArenaLayout FirstArena{
    MapImageWidth * 0.060f, MapImageWidth * 0.335f,
    MapImageWidth * 0.210f, MapImageWidth * 0.305f,
    3, 1
};
inline constexpr ArenaLayout SecondArena{
    MapImageWidth * 0.370f, MapImageWidth * 0.655f,
    MapImageWidth * 0.535f, MapImageWidth * 0.630f,
    4, 2
};
inline constexpr ArenaLayout ThirdArena{
    MapImageWidth * 0.690f, MapImageWidth * 0.980f,
    MapImageWidth * 0.855f, MapImageWidth * 0.955f,
    5, 3
};

inline constexpr float BodyHalfWidth = 28.f;
inline constexpr float FootHalfHeightMap = 10.f;
inline constexpr float PlayerBulletSpawnOffsetX = 38.f;
inline constexpr float PlayerBulletSpawnOffsetY = -74.f;
inline constexpr float PlayerBulletSpeed = 700.f;
inline const sf::Color PlayerBulletColor(250, 210, 80);
}}
