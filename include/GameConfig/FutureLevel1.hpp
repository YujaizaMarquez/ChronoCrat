#pragma once

#include "Shared.hpp"

namespace GameConfig
{


namespace FutureLevel1
{
struct ArenaLayout
{
    float minimumMapX;
    float maximumMapX;
    float spawnMinimumMapX;
    float spawnMaximumMapX;
    std::size_t robotCount;
};

struct HazardPoint
{
    float mapX;
    float mapY;
};

// Verifica que el nombre y las dimensiones coincidan con el nuevo archivo en assets/futuro/
inline constexpr char BackgroundPath[] =
    "assets/futuro/fondo_postapocaliptico_6400x704.png";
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
inline constexpr float WalkableMaximumMapY = 660.f;
inline constexpr float EnemyMinimumSpawnMapY = MapImageHeight * 0.825f;
inline constexpr float EnemyMaximumSpawnMapY = MapImageHeight * 0.920f;
inline constexpr float EnemyEntryOffsetMapX = 120.f;
inline constexpr float EnemyEntryArrivalDistance = 8.f;
inline constexpr float FootHalfHeightMap = 10.f;
inline constexpr std::array<Rect, 8> VehicleCollisionAreas{{
    {0.f, 460.f, 330.f, 90.f},
    {640.f, 435.f, 490.f, 105.f},
    {1580.f, 460.f, 310.f, 90.f},
    {2790.f, 440.f, 290.f, 105.f},
    {3480.f, 455.f, 270.f, 90.f},
    {4480.f, 450.f, 320.f, 95.f},
    {5500.f, 435.f, 330.f, 105.f},
    {6000.f, 435.f, 400.f, 105.f}
}};

// Hoyos con vapor radiactivo sobre el asfalto (hoyo 1 junto al carro volcado, hoyo 2 antes del segundo bus)
inline constexpr std::array<HazardPoint, 2> RadioactiveVentPositions{{
    {MapImageWidth * 0.480f, MapImageHeight * 0.900f},
    {MapImageWidth * 0.812f, MapImageHeight * 0.900f}
}};
inline constexpr std::array<MapPoint, 8> CoinPositions{{
    {250.f, 600.f}, {1000.f, 620.f}, {1800.f, 590.f}, {2500.f, 620.f},
    {3650.f, 590.f}, {4400.f, 620.f}, {5650.f, 590.f}, {6150.f, 620.f}
}};
inline constexpr float SteamHazardRadiusXMap = MapImageWidth * 0.011f;
inline constexpr float SteamHazardRadiusYMap = MapImageHeight * 0.030f;
inline constexpr int SteamDamage = 10;
inline constexpr float SteamDamageInterval = 0.75f;

// Drops de enemigos (botiquines y armas)
inline constexpr int MedkitDropChancePercent = 35;
inline constexpr int WeaponDropChancePercent = 15;

// Arenas: la 1 es limpia; la 2 y la 3 obligan a pelear alrededor de cada hoyo radiactivo
inline constexpr ArenaLayout FirstArena{
    MapImageWidth * 0.060f, MapImageWidth * 0.335f,
    MapImageWidth * 0.165f, MapImageWidth * 0.285f,
    3
};
inline constexpr ArenaLayout SecondArena{
    MapImageWidth * 0.370f, MapImageWidth * 0.655f,
    MapImageWidth * 0.505f, MapImageWidth * 0.615f,
    4
};
inline constexpr ArenaLayout ThirdArena{
    MapImageWidth * 0.690f, MapImageWidth * 0.980f,
    MapImageWidth * 0.835f, MapImageWidth * 0.945f,
    5
};

inline constexpr float BodyHalfWidth = 28.f;
inline constexpr float PlayerBulletSpawnOffsetX = 38.f;
inline constexpr float PlayerBulletSpawnOffsetY = -74.f;
inline constexpr float PlayerBulletSpeed = 700.f;
inline const sf::Color PlayerBulletColor(250, 210, 80);
}}
