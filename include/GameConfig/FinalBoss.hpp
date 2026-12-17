#pragma once

#include "Shared.hpp"

namespace GameConfig
{


namespace FinalBoss
{
inline constexpr char DataPath[] = "data/jefe_final.json";
inline constexpr char BossName[] = "EL INNOMBRABLE";

// Fondo temporal hasta que tus compañeros entreguen el escenario final
inline constexpr char BackgroundPath[] =
    "assets/states/mapa_sala_del_tiempo_6400x704.png";
inline constexpr float MapImageWidth = 6400.f;
inline constexpr float MapImageHeight = 704.f;

// Arena directa y compacta (sin pasillo previo)
inline constexpr float ArenaMinimumMapX = 120.f;
inline constexpr float ArenaMaximumMapX = 1720.f;
inline constexpr float PlayerStartMapX = 360.f;
inline constexpr float PlayerStartMapY = MapImageHeight * 0.870f;
inline constexpr float BossSpawnMapX = 1380.f;
inline constexpr float BossSpawnMapY = MapImageHeight * 0.870f;

inline constexpr float PlayerVisualScale = 2.5f;
inline constexpr float EnemyVisualScale = 2.5f;
inline constexpr float BossVisualScale = 3.4f;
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
inline constexpr float EnemyMinimumSpawnMapY = MapImageHeight * 0.810f;
inline constexpr float EnemyMaximumSpawnMapY = MapImageHeight * 0.935f;
inline constexpr float BodyHalfWidth = 28.f;
inline constexpr float EnemyEntryArrivalDistance = 10.f;
inline constexpr float PlayerBulletSpawnOffsetX = 38.f;
inline constexpr float PlayerBulletSpawnOffsetY = -74.f;
inline constexpr float PlayerBulletSpeed = 700.f;
inline const sf::Color PlayerBulletColor(250, 210, 80);

// Estadísticas principales y Escudo Híbrido
inline constexpr int MaxHealth = 1400;
inline constexpr int MaxShieldHealth = 240;
inline constexpr int MinionShieldDrain = 60;
inline constexpr int ExperienceReward = 1000;
inline constexpr float DetectionRange = 2600.f;
inline constexpr float StunDuration = 2.2f;
inline constexpr float StunDamageMultiplier = 1.5f;

// Teletransporte
inline constexpr float Phase1TeleportCooldown = 6.5f;
inline constexpr float Phase2TeleportCooldown = 4.8f;
inline constexpr float Phase3TeleportCooldown = 3.4f;
inline constexpr float TeleportTelegraphDuration = 0.45f;
inline constexpr float EmergencyTeleportRange = 150.f;

// Bolas de energía (abanico 2D)
inline constexpr float OrbSpeed = 370.f;
inline constexpr float OrbRadius = 18.f;
inline constexpr float OrbLifetime = 4.5f;
inline constexpr int Phase1OrbCount = 3;
inline constexpr int Phase2OrbCount = 5;
inline constexpr int Phase3OrbCount = 7;
inline constexpr int Phase1OrbDamage = 14;
inline constexpr int Phase2OrbDamage = 16;
inline constexpr int Phase3OrbDamage = 18;
inline constexpr float Phase1OrbCooldown = 3.2f;
inline constexpr float Phase2OrbCooldown = 2.6f;
inline constexpr float Phase3OrbCooldown = 2.1f;

// Rayos telegrafiados
inline constexpr float BeamWarningDuration = 0.65f;
inline constexpr float BeamActiveDuration = 0.32f;
inline constexpr float BeamHalfWidth = 24.f;
inline constexpr int Phase1BeamDamage = 20;
inline constexpr int Phase2BeamDamage = 24;
inline constexpr int Phase3BeamDamage = 28;
inline constexpr float Phase1BeamCooldown = 4.6f;
inline constexpr float Phase2BeamCooldown = 3.8f;
inline constexpr float Phase3BeamCooldown = 3.1f;

// Portales temporales y drops de refuerzos
inline constexpr float PortalCooldown = 20.f;
inline constexpr float PortalVisualDuration = 1.8f;
inline constexpr std::size_t MaxActiveMinions = 4;
inline constexpr int MinionMedkitDropChancePercent = 35;
inline constexpr int MinionWeaponDropChancePercent = 30;

// Tiempos cinematográficos
inline constexpr float IntroDuration = 1.8f;
inline constexpr float DefeatDuration = 2.2f;
inline constexpr float DefeatExplosionInterval = 0.30f;
}}
