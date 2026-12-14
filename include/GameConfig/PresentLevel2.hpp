#pragma once

#include "Shared.hpp"

namespace GameConfig
{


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
}}
