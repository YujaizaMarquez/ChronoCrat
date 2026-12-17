#include "include/levels/Level_future/FutureMiniBossOrbitalStrikeSystem.hpp"

#include "include/GameConfig.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>

void FutureMiniBossOrbitalStrikeSystem::spawn(
    bool phaseTwo,
    const sf::Vector2f& playerPosition,
    float worldScale,
    const sf::FloatRect& worldBounds,
    const std::optional<LevelArenaBounds>& activeArenaBounds)
{
    const int count = phaseTwo
        ? GameConfig::FutureMiniBoss::Phase2OrbitalCount
        : GameConfig::FutureMiniBoss::Phase1OrbitalCount;
    const float radius = (phaseTwo
        ? GameConfig::FutureMiniBoss::Phase2OrbitalRadiusMap
        : GameConfig::FutureMiniBoss::Phase1OrbitalRadiusMap) * worldScale;
    const float warning = phaseTwo
        ? GameConfig::FutureMiniBoss::Phase2OrbitalWarning
        : GameConfig::FutureMiniBoss::Phase1OrbitalWarning;
    const int damage = phaseTwo
        ? GameConfig::FutureMiniBoss::Phase2OrbitalDamage
        : GameConfig::FutureMiniBoss::Phase1OrbitalDamage;

    const float minimumX = activeArenaBounds.has_value()
        ? activeArenaBounds->minimumX + radius
        : worldBounds.position.x + radius;
    const float maximumX = activeArenaBounds.has_value()
        ? activeArenaBounds->maximumX - radius
        : worldBounds.position.x + worldBounds.size.x - radius;
    const float minimumY =
        GameConfig::FutureMiniBoss::WalkableMinimumMapY * worldScale;
    const float maximumY =
        GameConfig::FutureMiniBoss::WalkableMaximumMapY * worldScale;

    for (int index = 0; index < count; ++index)
    {
        sf::Vector2f targetPosition = playerPosition;
        if (index > 0)
        {
            const float fractionX =
                static_cast<float>(index) / static_cast<float>(count);
            targetPosition.x =
                minimumX + (maximumX - minimumX) * fractionX;
            targetPosition.y =
                minimumY + (maximumY - minimumY) *
                    ((index % 2 == 0) ? 0.30f : 0.74f);
        }
        targetPosition.x = std::clamp(targetPosition.x, minimumX, maximumX);
        targetPosition.y = std::clamp(targetPosition.y, minimumY, maximumY);

        orbitalStrikes.append(OrbitalStrike{
            targetPosition,
            0.f,
            warning,
            GameConfig::FutureMiniBoss::OrbitalBlastDuration,
            radius,
            damage,
            false
        });
    }
}

void FutureMiniBossOrbitalStrikeSystem::update(
    float deltaTime,
    Player& player,
    bool playerDefeated)
{
    for (std::size_t index = 0; index < orbitalStrikes.size();)
    {
        OrbitalStrike& strike = orbitalStrikes[index];
        strike.timer += deltaTime;

        if (!strike.detonated && strike.timer >= strike.warningDuration)
        {
            strike.detonated = true;
            if (!playerDefeated)
            {
                const sf::Vector2f difference =
                    player.getPosition() - strike.position;
                const float normalizedX = difference.x / strike.radius;
                const float normalizedY = difference.y / (strike.radius * 0.45f);
                if (normalizedX * normalizedX + normalizedY * normalizedY <= 1.f)
                {
                    player.takeHazardDamage(strike.damage);
                }
            }
        }

        if (strike.timer >= strike.warningDuration + strike.blastDuration)
        {
            orbitalStrikes.remove_pos(index);
        }
        else
        {
            ++index;
        }
    }
}

void FutureMiniBossOrbitalStrikeSystem::draw(sf::RenderWindow& window) const
{
    for (std::size_t index = 0; index < orbitalStrikes.size(); ++index)
    {
        const OrbitalStrike& strike = orbitalStrikes[index];
        if (!strike.detonated)
        {
            const float progress =
                std::clamp(strike.timer / strike.warningDuration, 0.f, 1.f);
            const float blink = 0.5f + 0.5f * std::sin(strike.timer * 26.f);

            sf::CircleShape outer(strike.radius);
            outer.setOrigin({strike.radius, strike.radius});
            outer.setScale({1.f, 0.45f});
            outer.setPosition(strike.position);
            outer.setFillColor(sf::Color(
                235,
                40,
                40,
                static_cast<std::uint8_t>(45.f + blink * 55.f)));
            outer.setOutlineThickness(3.f);
            outer.setOutlineColor(sf::Color(255, 110, 80, 220));
            window.draw(outer);

            const float innerRadius = strike.radius * progress;
            sf::CircleShape inner(innerRadius);
            inner.setOrigin({innerRadius, innerRadius});
            inner.setScale({1.f, 0.45f});
            inner.setPosition(strike.position);
            inner.setFillColor(sf::Color(255, 80, 50, 120));
            window.draw(inner);
        }
        else
        {
            const float blastProgress = std::clamp(
                (strike.timer - strike.warningDuration) / strike.blastDuration,
                0.f,
                1.f);
            const auto alpha =
                static_cast<std::uint8_t>((1.f - blastProgress) * 230.f);

            const float beamWidth =
                strike.radius * (1.1f - 0.5f * blastProgress);
            sf::RectangleShape beam({beamWidth, 1200.f});
            beam.setOrigin({beamWidth * 0.5f, 1200.f});
            beam.setPosition(strike.position);
            beam.setFillColor(sf::Color(255, 95, 55, alpha));
            window.draw(beam);

            sf::RectangleShape core({beamWidth * 0.4f, 1200.f});
            core.setOrigin({beamWidth * 0.2f, 1200.f});
            core.setPosition(strike.position);
            core.setFillColor(sf::Color(255, 245, 200, alpha));
            window.draw(core);

            const float waveRadius =
                strike.radius * (0.6f + 0.65f * blastProgress);
            sf::CircleShape wave(waveRadius);
            wave.setOrigin({waveRadius, waveRadius});
            wave.setScale({1.f, 0.45f});
            wave.setPosition(strike.position);
            wave.setFillColor(sf::Color(255, 165, 65, alpha));
            window.draw(wave);
        }
    }
}

void FutureMiniBossOrbitalStrikeSystem::clear()
{
    orbitalStrikes.clear();
}
