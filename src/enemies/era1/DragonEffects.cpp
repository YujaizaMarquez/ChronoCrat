#include "include/enemies/era1/Dragon.hpp"
#include "include/GameConfig.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

void Dragon::drawEffects(
    sf::RenderWindow& window,
    const Player& player)
{
    fireEffects.drawPatches(window, visualTimer);
    fireEffects.drawProjectiles(window);
    drawShadow(window);
    drawLandingImpact(window);
    drawDeathEffects(window);
    drawTelegraphs(window);
    drawBreath(window);
    fireEffects.drawBurn(window, player, visualTimer);
}
void Dragon::drawShadow(sf::RenderWindow& window)
{
    if (flightHeight <= 0.f)
    {
        return;
    }

    const float radius = 44.f * worldScale;
    sf::CircleShape shadow(radius);
    shadow.setOrigin({radius, radius});
    shadow.setScale({1.8f, 0.45f});
    shadow.setPosition({
        getPosition().x,
        data.spawnMapY * worldScale
    });
    shadow.setFillColor(sf::Color(30, 25, 30, 105));
    window.draw(shadow);
}

void Dragon::drawLandingImpact(sf::RenderWindow& window)
{
    if (landingImpactRemaining <= 0.f)
    {
        return;
    }

    const float progress =
        1.f - landingImpactRemaining /
              data.landingImpactDuration;
    const float radius =
        data.landingImpactRadius * worldScale * progress;
    sf::CircleShape landingShockwave(radius);
    landingShockwave.setOrigin({radius, radius});
    landingShockwave.setPosition(landingImpactPosition);
    landingShockwave.setFillColor(sf::Color::Transparent);
    landingShockwave.setOutlineColor(sf::Color(212, 196, 171, 190));
    landingShockwave.setOutlineThickness(4.f * worldScale);
    window.draw(landingShockwave);
}

void Dragon::drawDeathEffects(sf::RenderWindow& window)
{
    if (defeatCinematic && defeatTimer > 1.25f)
    {
        const float chargeT =
            std::clamp((defeatTimer - 1.25f) / 1.0f, 0.f, 1.f);
        const sf::Vector2f corePosition{
            getPosition().x,
            getPosition().y - 68.f * worldScale
        };

        for (int index = 0; index < 6; ++index)
        {
            const float degree =
                defeatTimer * 140.f +
                static_cast<float>(index) * 60.f;
            const float rayLength =
                (65.f + 150.f * chargeT) * worldScale;
            sf::RectangleShape ray({
                (6.f + 6.f * chargeT) * worldScale,
                rayLength
            });
            ray.setOrigin({
                ray.getSize().x * 0.5f,
                rayLength * 0.5f
            });
            ray.setPosition(corePosition);
            ray.setRotation(sf::degrees(degree));
            ray.setFillColor(sf::Color(
                245,
                220,
                255,
                static_cast<std::uint8_t>(
                    90.f + 145.f * chargeT)));
            window.draw(ray);
        }

        const float coreRadius =
            (18.f + 64.f * chargeT) * worldScale;
        sf::CircleShape core(coreRadius);
        core.setOrigin({coreRadius, coreRadius});
        core.setPosition(corePosition);
        core.setFillColor(sf::Color(
            245,
            230,
            255,
            static_cast<std::uint8_t>(
                140.f + 115.f * chargeT)));
        window.draw(core);
    }

    for (const DeathBurst& burst : deathBursts)
    {
        const float progress =
            std::clamp(burst.timer / burst.duration, 0.f, 1.f);
        const float radius =
            burst.maxRadius * (0.25f + 0.75f * progress);
        const auto alpha =
            static_cast<std::uint8_t>((1.f - progress) * 225.f);

        sf::CircleShape outer(radius);
        outer.setOrigin({radius, radius});
        outer.setPosition(burst.position);
        outer.setFillColor(sf::Color(
            burst.outerColor.r,
            burst.outerColor.g,
            burst.outerColor.b,
            alpha));
        window.draw(outer);

        const float innerRadius = radius * 0.52f;
        sf::CircleShape inner(innerRadius);
        inner.setOrigin({innerRadius, innerRadius});
        inner.setPosition(burst.position);
        inner.setFillColor(sf::Color(
            burst.coreColor.r,
            burst.coreColor.g,
            burst.coreColor.b,
            alpha));
        window.draw(inner);
    }
}

void Dragon::drawTelegraphs(sf::RenderWindow& window)
{
    if (defeatCinematic)
    {
        return;
    }

    if (phase == 1 && stompWindupRemaining > 0.f)
    {
        const float radius = data.stompRadius * worldScale;
        sf::CircleShape warning(radius);
        warning.setOrigin({radius, radius});
        warning.setPosition(stompTargetPosition);
        warning.setFillColor(sf::Color(210, 45, 37, 45));
        warning.setOutlineColor(sf::Color(255, 118, 76, 195));
        warning.setOutlineThickness(4.f * worldScale);
        window.draw(warning);
    }
    if (phase == 1 && stompImpactRemaining > 0.f)
    {
        const float progress =
            1.f - stompImpactRemaining /
                  data.stompImpactDuration;
        const float radius = std::max(
            12.f * worldScale,
            data.stompRadius * worldScale * progress);
        sf::CircleShape shockwave(radius);
        shockwave.setOrigin({radius, radius});
        shockwave.setPosition(stompImpactPosition);
        shockwave.setFillColor(sf::Color::Transparent);
        shockwave.setOutlineColor(sf::Color(255, 190, 75, 220));
        shockwave.setOutlineThickness(5.f * worldScale);
        window.draw(shockwave);
    }
    if (phase == 2 && !flying &&
        biteWindupRemaining > 0.f)
    {
        const float length = data.biteRange * worldScale;
        const float direction = isFacingRight() ? 1.f : -1.f;
        sf::RectangleShape biteWarning({
            length,
            data.biteTelegraphHeight * worldScale
        });
        biteWarning.setPosition({
            direction > 0.f
                ? getPosition().x
                : getPosition().x - length,
            getPosition().y -
                data.biteTelegraphOffsetY * worldScale
        });
        biteWarning.setFillColor(sf::Color(235, 47, 42, 55));
        biteWarning.setOutlineColor(sf::Color(255, 115, 64, 190));
        biteWarning.setOutlineThickness(3.f * worldScale);
        window.draw(biteWarning);
    }
    if (phase == 2 && biteImpactRemaining > 0.f)
    {
        const float radius =
            data.biteImpactRadius * worldScale;
        sf::CircleShape biteImpact(radius);
        biteImpact.setOrigin({radius, radius});
        biteImpact.setPosition(biteImpactPosition);
        biteImpact.setFillColor(sf::Color(255, 98, 45, 110));
        biteImpact.setOutlineColor(sf::Color(255, 215, 120, 220));
        biteImpact.setOutlineThickness(3.f * worldScale);
        window.draw(biteImpact);
    }
}

void Dragon::drawBreath(sf::RenderWindow& window)
{
    if (defeatCinematic ||
        gemAvailable ||
        phase != 3 ||
        (breathWindupRemaining <= 0.f &&
         breathRemaining <= 0.f))
    {
        return;
    }

    const float direction = isFacingRight() ? 1.f : -1.f;
    const sf::Vector2f position = getPosition();
    const float worldLeft = worldBounds.position.x;
    const float worldRight =
        worldBounds.position.x + worldBounds.size.x;
    const sf::View& view = window.getView();
    const float viewLeft =
        view.getCenter().x - view.getSize().x / 2.f;
    const float viewRight =
        view.getCenter().x + view.getSize().x / 2.f;
    const float fireStart =
        direction > 0.f ? position.x : worldLeft;
    const float fireEnd =
        direction > 0.f ? worldRight : position.x;
    const float visibleStart = std::max(fireStart, viewLeft);
    const float visibleEnd = std::min(fireEnd, viewRight);
    const bool active = breathRemaining > 0.f;
    if (visibleEnd <= visibleStart)
    {
        return;
    }

    const float beamHeight =
        (active ? 48.f : 12.f) * worldScale;
    const float beamCenterY =
        position.y - 25.f * worldScale;
    sf::RectangleShape glow({
        visibleEnd - visibleStart,
        beamHeight
    });
    glow.setPosition({
        visibleStart,
        beamCenterY - beamHeight / 2.f
    });
    glow.setFillColor(
        active
            ? sf::Color(255, 76, 11, 92)
            : sf::Color(255, 200, 57, 55));
    glow.setOutlineColor(
        active
            ? sf::Color(255, 150, 33, 155)
            : sf::Color(255, 227, 112, 145));
    glow.setOutlineThickness(2.f * worldScale);
    window.draw(glow);

    if (!active)
    {
        return;
    }

    sf::RectangleShape core({
        visibleEnd - visibleStart,
        12.f * worldScale
    });
    core.setPosition({
        visibleStart,
        beamCenterY - 6.f * worldScale
    });
    core.setFillColor(sf::Color(255, 184, 39, 195));
    window.draw(core);

    const float step = 46.f * worldScale;
    for (float x = visibleStart; x < visibleEnd; x += step)
    {
        const float flicker =
            std::sin(visualTimer * 16.f + x * 0.025f);
        const sf::Vector2f base(
            x,
            beamCenterY + 13.f * worldScale);
        DragonFireEffects::drawFlameTongue(
            window,
            base,
            14.f * worldScale,
            (26.f + 9.f * flicker) * worldScale,
            4.f * flicker * worldScale,
            sf::Color(255, 99, 14, 220));
        DragonFireEffects::drawFlameTongue(
            window,
            base,
            6.f * worldScale,
            (17.f + 5.f * flicker) * worldScale,
            2.f * flicker * worldScale,
            sf::Color(255, 224, 89, 235));
    }
}
