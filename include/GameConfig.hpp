#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <SFML/Graphics/Color.hpp>


namespace GameConfig
{
struct Rect
{
    float x;
    float y;
    float width;
    float height;
};

struct CollisionObstacle
{
    Rect bounds;
    bool blocksMovement;
    bool blocksProjectiles;
};

struct MapPoint
{
    float x;
    float y;
};

namespace Window
{
inline constexpr unsigned int FrameRateLimit = 60;
inline constexpr char Title[] = "ChronoCrat";
}

namespace Admin
{
inline constexpr std::uint64_t CheatCoins = 50000;
inline constexpr int CheatPlayerMaxHealth = 50000;
}

namespace Animation
{
inline constexpr int DefaultFrameWidth = 64;
inline constexpr int DefaultFrameHeight = 64;
inline constexpr float DefaultFrameDuration = 0.12f;
}

namespace Entity
{
inline constexpr char DefaultId[] = "heroe";
inline constexpr char DefaultName[] = "Heroe";
inline constexpr int DefaultHealth = 250;
inline constexpr int DefaultAttackDamage = 25;
inline constexpr float DefaultSpeed = 180.f;
inline constexpr float InitialX = 200.f;
inline constexpr float InitialY = 500.f;
}

namespace Player
{
inline constexpr char DataPath[] = "data/heroe.json";
inline constexpr int InitialLevel = 1;
inline constexpr int InitialExperience = 0;
inline constexpr int ExperiencePerLevel = 100;
inline constexpr float GrayPotionDuration = 15.f;
inline constexpr float GrayPotionSpeedMultiplier = 0.5f;
inline constexpr int AttackDamage = 35;
inline constexpr float AttackRange = 65.f;
inline constexpr float AttackCooldown = 0.45f;
}

namespace Enemy
{
inline constexpr char SoldierDataPath[] = "data/enemigo.json";
inline constexpr float DetectionRange = 250.f;
inline constexpr float AttackRange = 45.f;
inline constexpr int AttackDamage = 15;
inline constexpr float AttackCooldown = 1.2f;
inline constexpr float IdleWaitTime = 1.5f;
inline constexpr int ExperienceReward = 50;
inline constexpr float PatrolArrivalDistance = 5.f;
inline constexpr float MovementEpsilon = 0.001f;
}

namespace Inventory
{
inline constexpr std::size_t Capacity = 4;
}

namespace InventoryHud
{
inline constexpr float SlotSize = 76.f;
inline constexpr float SlotGap = 10.f;
inline constexpr float BottomMargin = 24.f;
inline constexpr float DigitThickness = 2.5f;
inline const sf::Color SelectedBackground(68, 61, 43, 235);
inline const sf::Color SlotBackground(20, 24, 30, 220);
inline const sf::Color SelectedOutline(255, 205, 85);
inline const sf::Color SlotOutline(155, 165, 175);
}

namespace Item
{
inline constexpr float PickupRadius = 48.f;
inline constexpr float PickupArrivalDistance = 8.f;
inline constexpr float PickupSpeed = 360.f;
inline constexpr float BobFrequency = 3.f;
inline constexpr float BobAmplitude = 4.f;
inline constexpr unsigned char BlackMaskThreshold = 8;
inline constexpr float HeldMeleeOffsetX = 34.f;
inline constexpr float HeldMeleeOffsetY = -44.f;
}

namespace Coin
{
inline constexpr char ImagePath[] =
    "assets/level_pandemia/moneda_girando_transparente_100x20.png";
inline constexpr int FrameWidth = 20;
inline constexpr int FrameHeight = 20;
inline constexpr int FrameCount = 5;
inline constexpr float FrameDuration = 0.1f;
inline constexpr float VisualScale = 2.5f;
inline constexpr float PickupRadius = 48.f;
inline constexpr unsigned int Value = 1;
inline constexpr int EnemyDropChancePercent = 30;
inline constexpr unsigned int EnemyDropMinimumValue = 1;
inline constexpr unsigned int EnemyDropMaximumValue = 10;
inline constexpr float PickupNoticeDuration = 1.2f;
inline constexpr float PickupNoticeRiseSpeed = 35.f;
}

namespace Gem
{
inline constexpr char FragmentImagePath[] = "assets/gema_fragmento.png";
inline constexpr char CompleteImagePath[] = "assets/gema_completa.png";
inline constexpr float PickupRadius = 85.f;
inline constexpr float FragmentVisualSize = 56.f;
inline constexpr float CompleteVisualSize = 86.f;
}

namespace Bullet
{
inline constexpr float Radius = 12.f;
inline constexpr float Lifetime = 3.f;
inline constexpr float CollisionStep = 4.f;
inline constexpr float TargetHalfWidth = 32.f;
inline constexpr float TargetHeight = 112.f;
inline const sf::Color DefaultColor(235, 75, 55);
}

namespace Weapon
{
inline constexpr char Mp40ImagePath[] = "assets/era1/guerra/mp40.jpeg";
inline constexpr int Mp40ImageWidth = 1408;
inline constexpr int Mp40ImageHeight = 768;
inline constexpr float Mp40VisualScale = 0.08f;
inline constexpr float Durability = 100.f;
inline constexpr float Damage = 25.f;
inline constexpr int MagazineCapacity = 30;
inline constexpr float FireInterval = 0.18f;
}

namespace Medkit
{
inline constexpr char ImagePath[] = "";
inline constexpr int ImageWidth = 32;
inline constexpr int ImageHeight = 24;
inline constexpr float VisualScale = 1.4f;
inline constexpr int MinimumHealAmount = 20;
inline constexpr int MaximumHealAmount = 100;
inline constexpr std::uint64_t ShopPrice = 8;
inline constexpr float HealNoticeDuration = 1.25f;
inline constexpr float HealNoticeRiseSpeed = 28.f;
}

namespace Soldier
{
inline constexpr float DetectionRange = 2000.f;
inline constexpr float ShotCooldown = 0.9f;
inline constexpr float ProjectileSpeed = 520.f;
inline constexpr int ProjectileDamage = 12;
inline constexpr float LaneTolerance = 10.f;
inline constexpr float MeleeRange = 140.f;
inline constexpr float FlankRadius = 108.f;
inline constexpr float FlankArrivalDistance = 8.f;
inline constexpr float FlankReachedDistance = 24.f;
inline constexpr float FullCircleRadians = 6.28318530718f;
inline constexpr float FlankStartAngleRadians = -1.57079632679f;
inline constexpr float SingleShooterDistance = 450.f;
inline constexpr float ClosestShooterDistance = 320.f;
inline constexpr float FarthestShooterDistance = 600.f;
inline constexpr float MinimumDistanceRatio = 0.7f;
inline constexpr float DefaultMinimumDistance = 180.f;
inline constexpr float MuzzleOffset = 60.f;
inline constexpr float MuzzleHeight = 64.f;
inline constexpr float SquadShotStagger = 1.f;
inline constexpr int ExperienceReward = GameConfig::Enemy::ExperienceReward;
}

namespace CombatHud
{
inline constexpr float AmmoPanelX = 20.f;
inline constexpr float AmmoPanelY = 46.f;
inline constexpr float AmmoPanelWidth = 108.f;
inline constexpr float AmmoPanelHeight = 40.f;
inline const sf::Color AmmoPanelColor(25, 25, 25, 220);
inline const sf::Color AmmoIconColor(235, 220, 165);
inline const sf::Color AmmoDigitColor(245, 220, 110);
inline constexpr float AmmoIconBodyX = 32.f;
inline constexpr float AmmoIconBodyY = 63.f;
inline constexpr float AmmoIconBodyWidth = 13.f;
inline constexpr float AmmoIconBodyHeight = 5.f;
inline constexpr float AmmoIconTipRadius = 2.5f;
inline constexpr float AmmoIconTipX = 46.f;
inline constexpr float AmmoIconTipY = 65.5f;
inline constexpr float AmmoFirstDigitX = 57.f;
inline constexpr float AmmoSecondDigitX = 78.f;
inline constexpr float AmmoDigitY = 52.f;
inline constexpr Rect AmmoSegmentTop{4.f, 0.f, 11.f, 3.f};
inline constexpr Rect AmmoSegmentUpperRight{14.f, 3.f, 3.f, 10.f};
inline constexpr Rect AmmoSegmentLowerRight{14.f, 14.f, 3.f, 10.f};
inline constexpr Rect AmmoSegmentBottom{4.f, 24.f, 11.f, 3.f};
inline constexpr Rect AmmoSegmentLowerLeft{0.f, 14.f, 3.f, 10.f};
inline constexpr Rect AmmoSegmentUpperLeft{0.f, 3.f, 3.f, 10.f};
inline constexpr Rect AmmoSegmentMiddle{4.f, 12.f, 11.f, 3.f};
}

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

}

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
}

namespace PastLevel3
{
inline constexpr char BackgroundPath[] =
    "assets/era1/medieval/medieval.png";
inline constexpr float MapImageWidth = 6400.f;
inline constexpr float MapImageHeight = 704.f;
inline constexpr float PlayerStartMapX = 150.f;
inline constexpr float PlayerStartMapY = 610.f;
inline constexpr float PlayerVisualScale = 2.5f;
inline constexpr float WalkableMinimumMapY = 520.f;
inline constexpr float WalkableMaximumMapY = 680.f;
inline constexpr float BodyHalfWidth = 28.f;
inline constexpr float BodyHeight = 36.f;
inline constexpr char DragonDataPath[] = "data/dragon_medieval.json";
inline constexpr char KnightDataPath[] = "data/knight.json";
inline constexpr std::array<MapPoint, 6> CoinPositions{{
    {900.f, 610.f}, {1850.f, 610.f}, {2720.f, 610.f},
    {3550.f, 610.f}, {5300.f, 610.f}, {6100.f, 610.f}
}};
inline constexpr std::array<CollisionObstacle, 6> CollisionObstacles{{
    {{0.f, 500.f, MapImageWidth, 4.f}, true, false},
    {{1460.f, 455.f, 390.f, 95.f}, true, true},
    {{2760.f, 85.f, 155.f, 425.f}, true, true},
    {{2970.f, 15.f, 175.f, 495.f}, true, true},
    {{3260.f, 425.f, 360.f, 110.f}, true, true},
    {{4010.f, 75.f, 900.f, 435.f}, true, true}
}};
inline constexpr float HealthBarWidth = 620.f;
inline constexpr float HealthBarHeight = 18.f;
inline constexpr float PlayerHealthBarWidth = 220.f;
inline constexpr float PlayerHealthBarMargin = 20.f;
inline constexpr float PlayerHealthBarTop = 78.f;
inline const sf::Color HealthBarBackground(35, 25, 32, 235);
inline const sf::Color DragonHealthBarColor(175, 55, 205, 255);
inline const sf::Color PlayerHealthBarColor(55, 190, 85);
}

namespace Level2
{
    inline constexpr const char* BackgroundPath = "assets/level_pandemia/fondo_pandemia_dia.png";
    inline constexpr float MapImageWidth = 3840.f;
    inline constexpr float MapImageHeight = 1080.f;

    inline constexpr float FirstWaveTriggerX = 900.f;
    inline constexpr float FirstWaveMinX = 700.f;
    inline constexpr float FirstWaveMaxX = 1800.f;
    inline constexpr float SecondWaveMinX = 1800.f;
    inline constexpr float SecondWaveMaxX = 3000.f;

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
    inline constexpr std::array<MapPoint, 10> CoinPositions{{
        {400.f, 970.f}, {900.f, 1010.f}, {1300.f, 930.f},
        {1750.f, 1010.f}, {2050.f, 930.f}, {2700.f, 1010.f},
        {3000.f, 930.f}, {3300.f, 1010.f}, {3550.f, 930.f},
        {3750.f, 1000.f}
    }};
    inline constexpr float PotionPickupRadius = 90.f;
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
    inline constexpr float InjectorPickupRadius = 90.f;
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

    inline constexpr std::array<CollisionObstacle, 0> Obstacles{};
}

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
inline constexpr char SniperSpritePath[] =
    "assets/level_maduro/francotirador_disparando_320x64.png";
inline constexpr float SniperCollisionMinimumMapX = 752.2f;
inline constexpr float SniperCollisionMaximumMapX = 1306.4f;
inline constexpr float SniperCollisionMinimumMapY = 487.36f;
inline constexpr float SniperCollisionMaximumMapY = 570.4f;
inline constexpr int SniperFrameSize = 64;
inline constexpr int SniperFrameCount = 5;
inline constexpr float SniperFrameDuration = 0.1f;
inline constexpr float SniperShotInterval = 1.2f;
inline constexpr float SniperProjectileSpeed = 800.f;
inline constexpr float SniperProjectileLifetime = 3.f;
inline constexpr float SniperProjectileRadius = 5.f;
inline constexpr int SniperProjectileDamage = 12;
inline constexpr float SniperSpecialProjectileRadius = 9.f;
inline constexpr int SniperSpecialProjectileDamage = 24;
inline constexpr float SniperMapX = 758.f;
inline constexpr float SniperMapY = 430.f;
inline constexpr int SniperHealth = 300;
}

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
}

namespace Robot
{
inline constexpr char DataPath[] = "data/robot.json";
inline constexpr float DetectionRange = 1800.f;
inline constexpr float MeleeRange = 95.f;
inline constexpr float MeleeChaseRange = 210.f;
inline constexpr int MeleeDamage = 18;
inline constexpr float MeleeCooldown = 1.0f;
inline constexpr float LaserRange = 620.f;
inline constexpr float LaserCooldown = 1.35f;
inline constexpr float LaserSpeed = 760.f;
inline constexpr int LaserDamage = 14;
inline constexpr float LaneTolerance = 14.f;
inline constexpr float MuzzleOffset = 54.f;
inline constexpr float MuzzleHeight = 64.f;
inline constexpr int ExperienceReward = 65;
inline const sf::Color LaserColor(60, 230, 255);
}

namespace Infected
{
inline constexpr char BiterDataPath[] = "data/mordedor.json";
inline constexpr float BiterDetectionRange = 900.f;
inline constexpr float BiterAttackRange = 68.f;
inline constexpr int BiterAttackDamage = 10;
inline constexpr float BiterAttackCooldown = 0.85f;
inline constexpr int BiterExperienceReward = 25;

inline constexpr char MacheteDataPath[] = "data/machetero.json";
inline constexpr float MacheteDetectionRange = 950.f;
inline constexpr float MacheteAttackRange = 88.f;
inline constexpr int MacheteAttackDamage = 20;
inline constexpr float MacheteAttackCooldown = 1.25f;
inline constexpr int MacheteExperienceReward = 45;

inline constexpr int MacheteFrenzyThresholdPercent = 40;
inline constexpr int MacheteFrenzyDamage = 26;
inline constexpr float MacheteFrenzyAttackCooldown = 0.78f;
inline constexpr float MacheteFrenzySpeedMultiplier = 1.45f;

inline constexpr float MacheteLungeMinRange = 105.f;
inline constexpr float MacheteLungeMaxRange = 240.f;
inline constexpr float MacheteLungeWindup = 0.34f;
inline constexpr float MacheteLungeFrenzyWindup = 0.22f;
inline constexpr float MacheteLungeDuration = 0.18f;
inline constexpr float MacheteLungeSpeedMultiplier = 2.15f;
inline constexpr float MacheteLungeFrenzySpeedMultiplier = 2.65f;
inline constexpr float MacheteLungeCooldown = 3.0f;
inline constexpr float MacheteLungeFrenzyCooldown = 1.75f;
}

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
}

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
}

namespace FutureSoldier
{
inline constexpr char DataPath[] = "data/soldado_futuro.json";
inline constexpr int MaxHealth = 75;
inline constexpr float ShotCooldown = 1.45f;
inline constexpr int ProjectileDamage = 10;
inline constexpr int ExperienceReward = 25;
}

namespace Chavezneitor
{
inline constexpr char DataPath[] = "data/chavezneitor.json";
inline constexpr int MaxHealth = 950;
inline constexpr int ExperienceReward = 400;
inline constexpr float DetectionRange = 2200.f;
inline constexpr float RangedRange = 920.f;
inline constexpr float LaneTolerance = 38.f;
inline constexpr float MuzzleOffset = 64.f;
inline constexpr float MuzzleHeight = 72.f;

inline constexpr float Phase1MeleeRange = 95.f;
inline constexpr int Phase1MeleeDamage = 20;
inline constexpr float Phase1MeleeCooldown = 1.3f;
inline constexpr float Phase1MeleeWindup = 0.25f;

inline constexpr float Phase2MeleeRange = 105.f;
inline constexpr int Phase2MeleeDamage = 26;
inline constexpr float Phase2MeleeCooldown = 1.0f;
inline constexpr float Phase2MeleeWindup = 0.20f;
inline constexpr float MeleeKnockbackDistance = 72.f;

inline constexpr int Phase1BurstCount = 4;
inline constexpr float Phase1BurstShotInterval = 0.14f;
inline constexpr float Phase1BurstCooldown = 1.6f;
inline constexpr int Phase1BulletDamage = 12;

inline constexpr int Phase2BurstCount = 6;
inline constexpr float Phase2BurstShotInterval = 0.10f;
inline constexpr float Phase2BurstCooldown = 1.15f;
inline constexpr int Phase2BulletDamage = 14;
inline constexpr float BulletSpeed = 680.f;
inline const sf::Color Phase1BulletColor(255, 165, 45);
inline const sf::Color Phase2BulletColor(255, 55, 75);

inline constexpr float SummonDuration = 1.5f;
inline constexpr float SummonCooldown = 18.f;
inline constexpr float ExposedDamageMultiplier = 1.6f;
inline constexpr float Phase2SpeedMultiplier = 1.25f;
inline constexpr float Phase2FlashDuration = 0.45f;
}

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
}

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
}

namespace LevelState
{
inline constexpr float CameraFollowSpeed = 5.f;
}

namespace Menu
{
struct ButtonLayout
{
    float x;
    float y;
    float width;
    float height;
};

inline constexpr int ReferenceWidth = 1920;
inline constexpr int ReferenceHeight = 1080;
inline constexpr std::size_t ButtonCount = 3;
inline constexpr int FrameWidth = 1280;
inline constexpr int FrameCount = 4;
inline constexpr float FrameDuration = 0.22f;
inline constexpr char BackgroundPath[] = "assets/states/fondo_animado.png";
inline constexpr float ButtonOutlineThickness = 2.f;
inline constexpr ButtonLayout NewGameButton{686.f, 509.f, 560.f, 85.f};
inline constexpr ButtonLayout ContinueButton{686.f, 643.f, 560.f, 83.f};
inline constexpr ButtonLayout ExitButton{686.f, 772.f, 560.f, 92.f};
}

namespace LevelMap
{
inline constexpr int FrameWidth = 1280;
inline constexpr int FrameCount = 5;
inline constexpr float FrameDuration = 0.22f;
inline constexpr char BackgroundPath[] = "assets/states/fondo_menu.png";
}

namespace StoryIntro
{
inline constexpr char ImageDirectory[] =
    "assets/historia/historia_zaifractur/con_texto";
inline constexpr float PageTurnDuration = 0.7f;
}

namespace FinalEnding
{
inline constexpr char GoodImageDirectory[] =
    "assets/historia/finales_alternativos/final_bueno/con_texto";
inline constexpr char BadImageDirectory[] =
    "assets/historia/finales_alternativos/final_malo/con_texto";
}
}
