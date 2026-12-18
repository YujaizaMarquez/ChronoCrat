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
inline constexpr int AttackDamage = 33;
inline constexpr float AttackRange = 65.f;
inline constexpr float AttackCooldown = 0.45f;
}

namespace PlayerStatusEffect
{
inline constexpr float BleedDuration = 3.2f;
inline constexpr float BleedTickInterval = 0.8f;
inline constexpr int BleedDamagePerTick = 3;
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
inline constexpr float HeldWeaponOffsetX = 18.f;
inline constexpr float HeldWeaponOffsetY = -58.f;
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
inline constexpr float Damage = 23.f;
inline constexpr int MagazineCapacity = 30;
inline constexpr float FireInterval = 0.18f;
}

namespace MeleeWeapon
{
inline constexpr float MaximumDurability = 100.f;
inline constexpr float DurabilityPerUse = 5.f;
}

namespace Medkit
{
inline constexpr char ImagePath[] = "";
inline constexpr int ImageWidth = 32;
inline constexpr int ImageHeight = 24;
inline constexpr float VisualScale = 1.4f;
inline constexpr int MinimumHealAmount = 20;
inline constexpr int MaximumHealAmount = 100;
inline constexpr std::uint64_t ShopPrice = 6;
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
inline constexpr float PlayerHealthBarX = 20.f;
inline constexpr float PlayerHealthBarY = 20.f;
inline constexpr float PlayerHealthBarWidth = 220.f;
inline constexpr float PlayerHealthBarHeight = 18.f;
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
