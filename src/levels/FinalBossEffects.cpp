#include "include/levels/FinalBossEffects.hpp"

#include "include/GameConfig.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>

void FinalBossEffects::initializePlayerHealth(int playerHealth)
{
    previousPlayerHp = playerHealth;
}

void FinalBossEffects::addPortal(
    const sf::Vector2f& position,
    const sf::Color& color)
{
    portals.append(TemporalPortal{
        position,
        0.f,
        GameConfig::FinalBoss::PortalVisualDuration,
        color
    });
}

void FinalBossEffects::addShieldDrainPulse(
    const sf::Vector2f& start,
    const sf::Vector2f& end)
{
    shieldPulses.append(ShieldDrainPulse{start, end, 0.f, 0.35f});
}

void FinalBossEffects::addExplosion(
    const sf::Vector2f& position,
    float duration,
    float maximumRadius)
{
    explosions.append(ExplosionEffect{
        position,
        0.f,
        duration,
        maximumRadius
    });
}

void FinalBossEffects::triggerScreenFlash(
    const sf::Color& color,
    float duration)
{
    screenFlashColor = color;
    screenFlashTimer = duration;
}

void FinalBossEffects::clearPortals()
{
    portals.clear();
}

void FinalBossEffects::update(
    float deltaTime,
    int playerHealth,
    bool detectPlayerDamage)
{
    for (std::size_t index = 0; index < portals.size();)
    {
        portals[index].timer += deltaTime;
        if (portals[index].timer >= portals[index].duration)
        {
            portals.remove_pos(index);
        }
        else
        {
            ++index;
        }
    }

    for (std::size_t index = 0; index < shieldPulses.size();)
    {
        shieldPulses[index].timer += deltaTime;
        if (shieldPulses[index].timer >= shieldPulses[index].duration)
        {
            shieldPulses.remove_pos(index);
        }
        else
        {
            ++index;
        }
    }

    for (std::size_t index = 0; index < explosions.size();)
    {
        explosions[index].timer += deltaTime;
        if (explosions[index].timer >= explosions[index].duration)
        {
            explosions.remove_pos(index);
        }
        else
        {
            ++index;
        }
    }

    if (detectPlayerDamage)
    {
        if (playerHealth < previousPlayerHp)
        {
            damageFlashTimer = 0.22f;
        }
        previousPlayerHp = playerHealth;
    }

    damageFlashTimer = std::max(0.f, damageFlashTimer - deltaTime);
    screenFlashTimer = std::max(0.f, screenFlashTimer - deltaTime);
}

void FinalBossEffects::drawPortals(sf::RenderWindow& window) const
{
    for (std::size_t index = 0; index < portals.size(); ++index)
    {
        const TemporalPortal& portal = portals[index];
        const float progress =
            std::clamp(portal.timer / portal.duration, 0.f, 1.f);
        const float openScale = progress < 0.2f
            ? (progress / 0.2f)
            : (progress > 0.8f ? (1.f - progress) / 0.2f : 1.f);
        const float spin = portal.timer * 14.f;
        const float radius = (52.f + 6.f * std::sin(spin)) * openScale;

        sf::CircleShape outer(radius);
        outer.setOrigin({radius, radius});
        outer.setScale({0.58f, 1.35f});
        outer.setPosition({portal.position.x, portal.position.y - 68.f});
        outer.setFillColor(sf::Color(
            portal.color.r,
            portal.color.g,
            portal.color.b,
            85));
        outer.setOutlineThickness(4.f);
        outer.setOutlineColor(portal.color);
        window.draw(outer);

        sf::CircleShape inner(radius * 0.55f);
        inner.setOrigin({radius * 0.55f, radius * 0.55f});
        inner.setScale({0.55f, 1.3f});
        inner.setPosition({portal.position.x, portal.position.y - 68.f});
        inner.setFillColor(sf::Color(25, 18, 42, 220));
        inner.setOutlineThickness(2.5f);
        inner.setOutlineColor(sf::Color(255, 255, 255, 180));
        window.draw(inner);
    }
}

void FinalBossEffects::drawWorldEffects(sf::RenderWindow& window) const
{
    for (std::size_t index = 0; index < shieldPulses.size(); ++index)
    {
        const ShieldDrainPulse& pulse = shieldPulses[index];
        const float progress =
            std::clamp(pulse.timer / pulse.duration, 0.f, 1.f);
        const sf::Vector2f position =
            pulse.start + (pulse.end - pulse.start) * progress;
        const auto alpha =
            static_cast<std::uint8_t>((1.f - progress) * 235.f);

        sf::CircleShape orb(16.f);
        orb.setOrigin({16.f, 16.f});
        orb.setPosition(position);
        orb.setFillColor(sf::Color(90, 240, 255, alpha));
        orb.setOutlineThickness(3.f);
        orb.setOutlineColor(sf::Color(255, 255, 255, alpha));
        window.draw(orb);
    }

    for (std::size_t index = 0; index < explosions.size(); ++index)
    {
        const ExplosionEffect& explosion = explosions[index];
        const float progress =
            std::clamp(explosion.timer / explosion.duration, 0.f, 1.f);
        const float radius =
            explosion.maxRadius * (0.25f + 0.75f * progress);
        const auto alpha =
            static_cast<std::uint8_t>((1.f - progress) * 220.f);

        sf::CircleShape outer(radius);
        outer.setOrigin({radius, radius});
        outer.setPosition(explosion.position);
        outer.setFillColor(sf::Color(200, 75, 255, alpha));
        window.draw(outer);

        sf::CircleShape core(radius * 0.52f);
        core.setOrigin({radius * 0.52f, radius * 0.52f});
        core.setPosition(explosion.position);
        core.setFillColor(sf::Color(255, 245, 225, alpha));
        window.draw(core);
    }
}

void FinalBossEffects::drawScreenEffects(sf::RenderWindow& window) const
{
    const sf::Vector2u windowSize = window.getSize();
    if (damageFlashTimer > 0.f)
    {
        const auto alpha =
            static_cast<std::uint8_t>((damageFlashTimer / 0.22f) * 110.f);
        sf::RectangleShape flash({
            static_cast<float>(windowSize.x),
            static_cast<float>(windowSize.y)
        });
        flash.setFillColor(sf::Color(
            damageFlashColor.r,
            damageFlashColor.g,
            damageFlashColor.b,
            alpha));
        window.draw(flash);
    }

    if (screenFlashTimer > 0.f)
    {
        const auto alpha = static_cast<std::uint8_t>(
            std::clamp(screenFlashTimer / 0.45f, 0.f, 1.f) * 125.f);
        sf::RectangleShape flash({
            static_cast<float>(windowSize.x),
            static_cast<float>(windowSize.y)
        });
        flash.setFillColor(sf::Color(
            screenFlashColor.r,
            screenFlashColor.g,
            screenFlashColor.b,
            alpha));
        window.draw(flash);
    }
}
