#pragma once

#include "include/levels/LevelTree.hpp"
#include <SFML/Graphics.hpp>

enum class EraGemCinematicPhase
{
    None,
    FragmentAcquired,
    Orbiting,
    Merging,
    WhiteFlash,
    PortalOpen
};

struct EraGemRenderState
{
    bool fragmentSpawned = false;
    bool fragmentCollected = false;
    LevelEra fragmentEra = LevelEra::None;
    sf::Vector2f fragmentPosition{0.f, 0.f};
    float fragmentPulseTimer = 0.f;

    EraGemCinematicPhase phase = EraGemCinematicPhase::None;
    float cinematicTimer = 0.f;
    float portalAnimationTimer = 0.f;
    float flashAlpha = 0.f;
    sf::Vector2f cinematicCenter{0.f, 0.f};
    int collectedCount = 0;
};
