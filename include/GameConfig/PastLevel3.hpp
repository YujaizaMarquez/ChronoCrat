#pragma once

#include "Shared.hpp"

namespace GameConfig
{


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
}}
