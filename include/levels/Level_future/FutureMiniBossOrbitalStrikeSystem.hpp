#pragma once

#include "include/Player.hpp"
#include "include/levels/LevelState.hpp"
#include <array.hpp>
#include <optional>
#include <SFML/Graphics.hpp>

class FutureMiniBossOrbitalStrikeSystem
{
public:
    void spawn(
        bool phaseTwo,
        const sf::Vector2f& playerPosition,
        float worldScale,
        const sf::FloatRect& worldBounds,
        const std::optional<LevelArenaBounds>& activeArenaBounds);
    void update(float deltaTime, Player& player, bool playerDefeated);
    void draw(sf::RenderWindow& window) const;
    void clear();

private:
    struct OrbitalStrike
    {
        sf::Vector2f position;
        float timer = 0.f;
        float warningDuration = 1.f;
        float blastDuration = 0.38f;
        float radius = 75.f;
        int damage = 22;
        bool detonated = false;
    };

    Designar::DynArray<OrbitalStrike> orbitalStrikes;
};
