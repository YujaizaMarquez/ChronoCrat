#pragma once

#include "Shared.hpp"

namespace GameConfig
{


namespace FutureMiniBoss
{
struct MixedArenaLayout
{
    float minimumMapX;
    float maximumMapX;
    float spawnMinimumMapX;
    float spawnMaximumMapX;
    std::size_t soldierCount;
    std::size_t robotCount;
};

// Cambia esta ruta y dimensiones cuando tengas el fondo definitivo del nivel 3
inline constexpr char BackgroundPath[] = "assets/futuro/mapa_venezuela_futurista_6400x704.png";
inline constexpr float MapImageWidth = 6400.f;
inline constexpr float MapImageHeight = 704.f;

inline constexpr float PlayerStartMapX = MapImageWidth * 0.035f;
inline constexpr float PlayerStartMapY = MapImageHeight * 0.870f;
inline constexpr float PlayerVisualScale = 2.5f;
inline constexpr float EnemyVisualScale = 2.5f;
inline constexpr float BossVisualScale = 1.8f;
inline constexpr int PlayerAttackDamage = 35;
inline constexpr float PlayerAttackRange = 130.f;
inline constexpr float PlayerAttackCooldown = 0.45f;
inline constexpr float WeaponSpawnOffsetX = 70.f;
inline constexpr float WeaponSpawnOffsetY = -8.f;
inline constexpr float WeaponPickupRadius = 80.f;
inline constexpr float EquippedWeaponFacingOffset = 18.f;
inline constexpr float EquippedWeaponHeightOffset = -58.f;

inline constexpr float WalkableMinimumMapY = MapImageHeight * 0.780f;
inline constexpr float WalkableMaximumMapY = MapImageHeight * 0.960f;
inline constexpr float EnemyMinimumSpawnMapY = MapImageHeight * 0.820f;
inline constexpr float EnemyMaximumSpawnMapY = MapImageHeight * 0.930f;
inline constexpr float EnemyEntryOffsetMapX = 140.f;
inline constexpr float EnemyEntryArrivalDistance = 10.f;
inline constexpr float BodyHalfWidth = 28.f;

inline constexpr float PlayerBulletSpawnOffsetX = 38.f;
inline constexpr float PlayerBulletSpawnOffsetY = -74.f;
inline constexpr float PlayerBulletSpeed = 700.f;
inline const sf::Color PlayerBulletColor(250, 210, 80);

// Arenas 1 a 3 (27 enemigos en total) + Arena 4 (Chavezneitor)
inline constexpr MixedArenaLayout FirstArena{
    MapImageWidth * 0.10f, MapImageWidth * 0.30f,
    MapImageWidth * 0.20f, MapImageWidth * 0.28f,
    4, 2
};
inline constexpr MixedArenaLayout SecondArena{
    MapImageWidth * 0.34f, MapImageWidth * 0.54f,
    MapImageWidth * 0.44f, MapImageWidth * 0.52f,
    5, 4
};
inline constexpr MixedArenaLayout ThirdArena{
    MapImageWidth * 0.58f, MapImageWidth * 0.78f,
    MapImageWidth * 0.67f, MapImageWidth * 0.76f,
    7, 5
};
inline constexpr float BossArenaMinimumMapX = MapImageWidth * 0.82f;
inline constexpr float BossArenaMaximumMapX = MapImageWidth * 0.99f;
inline constexpr float BossSpawnMapX = MapImageWidth * 0.93f;
inline constexpr float BossSpawnMapY = MapImageHeight * 0.875f;

// Drops normales (Arenas 1-3) y potenciados (Arena 4)
inline constexpr int NormalMedkitDropChancePercent = 18;
inline constexpr int NormalWeaponDropChancePercent = 15;
inline constexpr int BossWaveMedkitDropChancePercent = 35;
inline constexpr int BossWaveWeaponDropChancePercent = 30;

// Invocación y ataque orbital
inline constexpr std::size_t MaxActiveMinions = 4;
inline constexpr int Phase1OrbitalCount = 2;
inline constexpr float Phase1OrbitalRadiusMap = 75.f;
inline constexpr float Phase1OrbitalWarning = 1.05f;
inline constexpr int Phase1OrbitalDamage = 22;

inline constexpr int Phase2OrbitalCount = 4;
inline constexpr float Phase2OrbitalRadiusMap = 80.f;
inline constexpr float Phase2OrbitalWarning = 0.85f;
inline constexpr int Phase2OrbitalDamage = 28;
inline constexpr float OrbitalBlastDuration = 0.38f;

// Tiempos cinematográficos
inline constexpr float BossIntroDuration = 1.6f;
inline constexpr float BossDefeatDuration = 1.8f;
inline constexpr float BossDefeatExplosionInterval = 0.35f;

inline constexpr std::array<MapPoint, 10> CoinPositions{{
    {320.f, 600.f}, {950.f, 620.f}, {1650.f, 595.f}, {2350.f, 625.f},
    {3050.f, 600.f}, {3750.f, 625.f}, {4450.f, 595.f}, {4980.f, 625.f},
    {5550.f, 605.f}, {6050.f, 620.f}
}};
}}
