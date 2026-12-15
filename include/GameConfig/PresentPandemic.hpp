#pragma once

#include "Shared.hpp"

namespace GameConfig
{


namespace Level2
{
    inline constexpr const char* BackgroundPath = "assets/level_pandemia/fondo_pandemia_dia.png";
    inline constexpr float MapImageWidth = 3840.f;
    inline constexpr float MapImageHeight = 1080.f;

    inline constexpr float WalkableMinimumMapY = 870.f;
    inline constexpr float WalkableMaximumMapY = 1080.f;
    inline constexpr float FirstWaveTriggerX = 900.f;
    inline constexpr float FirstWaveMinX = 700.f;
    inline constexpr float FirstWaveMaxX = 1800.f;
    inline constexpr float SecondWaveMinX = 1800.f;
    inline constexpr float SecondWaveMaxX = 3000.f;
    inline constexpr std::array<MapPoint, 5> FirstWaveScientistPositions{{
        {1100.f, 880.f},
        {1250.f, 940.f},
        {1400.f, 1000.f},
        {1550.f, 1060.f},
        {1700.f, 920.f}
    }};
    inline constexpr std::array<MapPoint, 6> SecondWaveScientistPositions{{
        {2000.f, 880.f},
        {2160.f, 940.f},
        {2320.f, 1000.f},
        {2480.f, 1060.f},
        {2640.f, 920.f},
        {2800.f, 980.f}
    }};

    inline constexpr float PlayerStartMapX = 300.f;

    inline constexpr float PlayerStartMapY = 900.f;
    inline constexpr float PlayerVisualScale = 2.5f;
    inline constexpr char PlayerWalkSpritePath[] =
        "assets/level_pandemia/caminar.png";
    inline constexpr char PlayerMaskedWalkSpritePath[] =
        "assets/level_pandemia/caminar_tapabocas.png";
    inline constexpr char PlayerAttackSpritePath[] =
        "assets/level_pandemia/ataque_golpes.png";
    inline constexpr char PlayerDeathSpritePath[] =
        "assets/level_pandemia/morir.png";
    inline constexpr char FireAnimationSpritePath[] =
        "assets/level_pandemia/personaje_fuego_320x64.png";
    inline constexpr char TapabocasImagePath[] =
        "assets/level_pandemia/tapabocas_girando.png";
    inline constexpr float TapabocasMapX = 1038.f;
    inline constexpr float TapabocasMapY = 866.f;
    inline constexpr float TapabocasEquipRadius = 90.f;
    inline constexpr float TapabocasVisualScale = 3.f;
    inline constexpr char GrayPotionImagePath[] =
        "assets/level_pandemia/pocion_gris_girando_transparente_100x20.png";
    inline constexpr char OrangePotionImagePath[] =
        "assets/level_pandemia/pocion_naranja_girando_transparente_100x20.png";
    inline constexpr float GrayPotionMapX = 677.f;
    inline constexpr float GrayPotionMapY = 979.f;
    inline constexpr float OrangePotionMapX = 2360.f;
    inline constexpr float OrangePotionMapY = 1056.f;
    inline constexpr char VirusTubeImagePath[] =
        "assets/level_pandemia/tubo_virus_transparente.png";
    inline constexpr std::array<MapPoint, 10> CoinPositions{{
        {400.f, 970.f}, {900.f, 1010.f}, {1300.f, 930.f},
        {1750.f, 1010.f}, {2050.f, 930.f}, {2700.f, 1010.f},
        {3000.f, 930.f}, {3300.f, 1010.f}, {3550.f, 930.f},
        {3750.f, 1000.f}
    }};
    inline constexpr float WorldItemPickupRadius = 90.f;
    inline constexpr float PotionPickupRadius = WorldItemPickupRadius;
    inline constexpr float PotionVisualScale = 3.f;
    inline constexpr float PotionFrameDuration = 0.1f;
    inline constexpr float FireAnimationVisualScale = 2.5f;
    inline constexpr float FireAnimationFrameDuration = 0.1f;
    inline constexpr int FireAnimationFrameWidth = 64;
    inline constexpr int FireAnimationFrameHeight = 64;
    inline constexpr int FireAnimationReadyFrameCount = 4;
    inline constexpr int FireAnimationShotFrame = 4;
    inline constexpr float FireShotAnimationDuration = 0.15f;
    inline constexpr float FireProjectileRadius = 80.f;
    inline constexpr float FireProjectileSpeed = 900.f;
    inline constexpr float FireProjectileLifetime = 2.5f;
    inline constexpr float FireProjectileDamageFraction = 0.5f;
    inline const sf::Color FireProjectileColor{255, 105, 20, 230};
    inline constexpr char SerpentAttackSpritePath[] =
        "assets/level_pandemia/serpiente_murcielago_ataque.png";
    inline constexpr char SerpentDeathSpritePath[] =
        "assets/level_pandemia/serpiente_murcielago_muriendo.png";
    inline constexpr char ScientistAttackSpritePath[] =
        "assets/level_pandemia/transparente_cientifico_1_disparando.png";
    inline constexpr float ScientistDetectionRange = 1000.f;
    inline constexpr float ScientistAttackRange = 800.f;
    inline constexpr float ScientistShotCooldown = 1.4f;
    inline constexpr float ScientistProjectileSpeed = 600.f;
    inline constexpr float ScientistLaneTolerance = 24.f;
    inline constexpr float ScientistMuzzleOffset = 28.f;
    inline constexpr float ScientistMuzzleHeight = 38.f;
    inline constexpr int ScientistProjectileDamage = 8;
    inline constexpr float ScientistProjectileRadius = Bullet::Radius;
    inline const sf::Color ScientistProjectileColor{60, 255, 90};
    inline constexpr float SerpentMapX = MapImageWidth - 200.f;
    inline constexpr float SerpentMapY = 900.f;
    inline constexpr float SerpentVisualScale = 2.5f;
    inline constexpr float SerpentDetectionRange = 700.f;
    inline constexpr float SerpentAttackRange = 110.f;
    inline constexpr int SerpentAttackDamage = 20;
    inline constexpr float SerpentAttackCooldown = 1.f;
    inline constexpr int PlayerAttackDamage = 20;
    inline constexpr float PlayerAttackRange = 80.f;
    inline constexpr float PlayerAttackCooldown = 0.35f;

    inline constexpr float InjectorInitialMapX = 600.f;
    inline constexpr float InjectorInitialMapY = 900.f;
    inline constexpr float InjectorMapX = 1517.f;
    inline constexpr float InjectorMapY = 865.f;
    inline constexpr char InjectorImagePath[] =
        "assets/level_pandemia/inyeccion.png";
    inline constexpr int InjectorFrameWidth = 32;
    inline constexpr int InjectorFrameHeight = 32;
    inline constexpr float InjectorVisualScale = 1.8f;
    struct VirusTubePosition
    {
        float x;
        float y;
    };
    inline constexpr std::array<VirusTubePosition, 4> VirusTubePositions{{
        {1190.f, 800.f},
        {2197.f, 782.f},
        {2474.f, 782.f},
        {3219.f, 876.f}
    }};
    inline constexpr int VirusTubeFrameWidth = 64;
    inline constexpr int VirusTubeFrameHeight = 64;
    inline constexpr int VirusTubeFrameCount = 5;
    inline constexpr float VirusTubeFrameDuration = 0.1f;
    inline constexpr float VirusTubeVisualScale = 3.f;
    inline constexpr int VirusTubeDamage = 10;
    inline constexpr float VirusTubeDamageInterval = 0.75f;
    inline constexpr float MedkitMapX = 2335.f;
    inline constexpr float MedkitMapY = 1014.f;

    inline constexpr float EnemyEntryOffsetMapX = 250.f;
    inline constexpr float EnemyEntryArrivalDistance = 12.f;
    inline constexpr float EnemyVisualScale = 1.f;
    inline constexpr float BodyHalfWidth = 24.f;
    inline constexpr float BodyHeight = 64.f;

    inline constexpr float EquippedWeaponFacingOffset = 28.f;
    inline constexpr float EquippedWeaponHeightOffset = -24.f;

    inline constexpr float HealthBarMargin = 20.f;
    inline constexpr float HealthBarWidth = 220.f;
    inline constexpr float HealthBarHeight = 18.f;
    inline constexpr float EnemyHealthBarRightOffset = 240.f;
    inline const sf::Color HealthBarBackground{40, 40, 40, 220};
    inline const sf::Color PlayerHealthBarColor{70, 210, 110, 255};
    inline const sf::Color EnemyHealthBarColor{220, 65, 65, 255};

    inline constexpr float PlayerBulletSpawnOffsetX = 36.f;
    inline constexpr float PlayerBulletSpawnOffsetY = -24.f;
    inline constexpr float PlayerBulletSpeed = 950.f;
    inline const sf::Color PlayerBulletColor{255, 220, 90, 255};
}}
