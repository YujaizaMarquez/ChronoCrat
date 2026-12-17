#include "include/levels/Level_future/FutureMiniBossEffects.hpp"

#include <algorithm>
#include <cstdint>

void FutureMiniBossEffects::initializePlayerHealth(int playerHealth)
{
    previousPlayerHp = playerHealth;
}

void FutureMiniBossEffects::addExplosion(
    const sf::Vector2f& position,
    float duration,
    float maximumRadius)
{
    explosions.append(ExplosionEffect{position, 0.f, duration, maximumRadius});
}

void FutureMiniBossEffects::triggerScreenFlash(
    const sf::Color& color,
    float duration)
{
    screenFlashColor = color;
    screenFlashTimer = duration;
}

void FutureMiniBossEffects::update(
    float deltaTime,
    int playerHealth,
    bool detectPlayerDamage)
{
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
            damageFlashColor = sf::Color(220, 30, 30);
            damageFlashTimer = 0.22f;
        }
        previousPlayerHp = playerHealth;
    }

    damageFlashTimer = std::max(0.f, damageFlashTimer - deltaTime);
    screenFlashTimer = std::max(0.f, screenFlashTimer - deltaTime);
}

void FutureMiniBossEffects::drawWorldEffects(sf::RenderWindow& window) const
{
    for (std::size_t index = 0; index < explosions.size(); ++index)
    {
        const ExplosionEffect& explosion = explosions[index];
        const float progress =
            std::clamp(explosion.timer / explosion.duration, 0.f, 1.f);
        const float radius =
            explosion.maxRadius * (0.25f + 0.75f * progress);
        const auto alpha =
            static_cast<std::uint8_t>((1.f - progress) * 215.f);

        sf::CircleShape outer(radius);
        outer.setOrigin({radius, radius});
        outer.setPosition(explosion.position);
        outer.setFillColor(sf::Color(255, 115, 35, alpha));
        window.draw(outer);

        sf::CircleShape core(radius * 0.55f);
        core.setOrigin({radius * 0.55f, radius * 0.55f});
        core.setPosition(explosion.position);
        core.setFillColor(sf::Color(255, 245, 175, alpha));
        window.draw(core);
    }
}

void FutureMiniBossEffects::drawScreenEffects(sf::RenderWindow& window) const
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
