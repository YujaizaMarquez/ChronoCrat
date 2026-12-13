#include "include/enemies/era1/Dragon.hpp"
#include "include/GameConfig.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

void Dragon::drawEffects(
    sf::RenderWindow& window,
    const Player& player)
{
    drawFirePatches(window);
    drawFireProjectiles(window);
    drawShadow(window);
    drawLandingImpact(window);
    drawDeathEffects(window);
    drawTelegraphs(window);
    drawBreath(window);
    drawBurn(window, player);
}

void Dragon::drawFirePatches(sf::RenderWindow& window)
{
    for (const FirePatch& patch : firePatches)
    {
        const float pulse =
            0.9f + 0.1f * std::sin(visualTimer * 13.f +
                                   patch.position.x * 0.025f);
        const float radius = patch.radius;
        sf::CircleShape glow(radius * 1.35f);
        glow.setOrigin({radius * 1.35f, radius * 1.35f});
        glow.setPosition(patch.position);
        glow.setFillColor(sf::Color(255, 74, 9, 55));
        window.draw(glow);

        sf::CircleShape base(radius * 0.62f);
        base.setOrigin({radius * 0.62f, radius * 0.62f});
        base.setScale({1.55f, 0.42f});
        base.setPosition({
            patch.position.x,
            patch.position.y + 3.f * worldScale
        });
        base.setFillColor(sf::Color(155, 38, 9, 205));
        base.setOutlineColor(sf::Color(255, 125, 22, 185));
        base.setOutlineThickness(2.f * worldScale);
        window.draw(base);

        for (int tongueIndex = 0; tongueIndex < 3; ++tongueIndex)
        {
            const float index = static_cast<float>(tongueIndex);
            const float sway =
                std::sin(visualTimer * 15.f + index * 2.1f) *
                radius * 0.12f;
            const float xOffset =
                (index - 1.f) * radius * 0.48f;
            const float height =
                radius * (0.72f + 0.22f * pulse - index * 0.035f);
            const float width =
                radius * (0.22f - index * 0.025f);
            const sf::Vector2f tongueBase(
                patch.position.x + xOffset,
                patch.position.y + 4.f * worldScale);
            drawFlameTongue(
                window,
                tongueBase,
                width,
                height,
                sway,
                sf::Color(
                    255,
                    91 + tongueIndex * 12,
                    12,
                    230));
            if (tongueIndex == 1)
            {
                drawFlameTongue(
                    window,
                    tongueBase,
                    width * 0.48f,
                    height * 0.65f,
                    sway * 0.45f,
                    sf::Color(255, 214, 75, 235));
            }
        }
    }
}

void Dragon::drawFireProjectiles(sf::RenderWindow& window)
{
    for (const FireProjectile& projectile : fireProjectiles)
    {
        const float radius = projectile.radius;
        const float speed = std::hypot(
            projectile.velocity.x,
            projectile.velocity.y);
        const sf::Vector2f trailDirection =
            speed > 0.f
                ? -projectile.velocity / speed
                : sf::Vector2f(0.f, -1.f);
        for (int trailIndex = 3; trailIndex > 0; --trailIndex)
        {
            const float trailScale =
                1.f - static_cast<float>(trailIndex) * 0.17f;
            const float trailRadius = radius * trailScale;
            sf::CircleShape trail(trailRadius);
            trail.setOrigin({trailRadius, trailRadius});
            trail.setPosition(
                projectile.position +
                trailDirection * radius *
                    static_cast<float>(trailIndex) * 0.78f);
            trail.setFillColor(sf::Color(
                255,
                91,
                16,
                static_cast<std::uint8_t>(
                    75 + (3 - trailIndex) * 35)));
            window.draw(trail);
        }

        sf::CircleShape glow(radius * 1.65f);
        glow.setOrigin({radius * 1.65f, radius * 1.65f});
        glow.setPosition(projectile.position);
        glow.setFillColor(sf::Color(255, 61, 8, 105));
        window.draw(glow);

        sf::CircleShape fireball(radius);
        fireball.setOrigin({radius, radius});
        fireball.setPosition(projectile.position);
        fireball.setFillColor(sf::Color(255, 105, 18));
        fireball.setOutlineColor(sf::Color(255, 220, 92));
        fireball.setOutlineThickness(2.5f * worldScale);
        window.draw(fireball);

        const float coreRadius = radius * 0.48f;
        sf::CircleShape core(coreRadius);
        core.setOrigin({coreRadius, coreRadius});
        core.setPosition(
            projectile.position +
            sf::Vector2f(-radius * 0.16f, -radius * 0.16f));
        core.setFillColor(sf::Color(255, 238, 150));
        window.draw(core);
    }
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
        drawFlameTongue(
            window,
            base,
            14.f * worldScale,
            (26.f + 9.f * flicker) * worldScale,
            4.f * flicker * worldScale,
            sf::Color(255, 99, 14, 220));
        drawFlameTongue(
            window,
            base,
            6.f * worldScale,
            (17.f + 5.f * flicker) * worldScale,
            2.f * flicker * worldScale,
            sf::Color(255, 224, 89, 235));
    }
}

void Dragon::drawBurn(
    sf::RenderWindow& window,
    const Player& player)
{
    if (burnRemaining <= 0.f)
    {
        return;
    }

    const sf::Vector2f position = player.getPosition();
    const float pulse = std::sin(visualTimer * 18.f);
    const float radius = 36.f * worldScale;
    sf::CircleShape glow(radius);
    glow.setOrigin({radius, radius});
    glow.setPosition({
        position.x,
        position.y - 20.f * worldScale
    });
    glow.setFillColor(sf::Color(255, 70, 10, 78));
    window.draw(glow);

    for (int tongueIndex = 0; tongueIndex < 3; ++tongueIndex)
    {
        const float index = static_cast<float>(tongueIndex);
        const float width =
            (9.f + (2.f - index) * 2.f) * worldScale;
        const float height =
            (34.f + 10.f * std::sin(
                visualTimer * 17.f + index)) *
            worldScale;
        const sf::Vector2f base(
            position.x + (index - 1.f) * 16.f * worldScale,
            position.y + 4.f * worldScale);
        drawFlameTongue(
            window,
            base,
            width,
            height,
            pulse * 3.f * worldScale,
            sf::Color(
                255,
                105 + tongueIndex * 22,
                15,
                225));
        if (tongueIndex == 1)
        {
            drawFlameTongue(
                window,
                base,
                width * 0.45f,
                height * 0.58f,
                pulse * 1.5f * worldScale,
                sf::Color(255, 224, 90, 235));
        }
    }
}

void Dragon::drawFlameTongue(
    sf::RenderWindow& window,
    const sf::Vector2f& base,
    float width,
    float height,
    float sway,
    const sf::Color& color)
{
    sf::ConvexShape flame;
    flame.setPointCount(7);
    flame.setPoint(0, {-width, 0.f});
    flame.setPoint(1, {-width * 0.72f, -height * 0.4f});
    flame.setPoint(2, {-width * 0.34f, -height * 0.58f});
    flame.setPoint(3, {sway, -height});
    flame.setPoint(4, {width * 0.3f, -height * 0.66f});
    flame.setPoint(5, {width * 0.7f, -height * 0.36f});
    flame.setPoint(6, {width, 0.f});
    flame.setPosition(base);
    flame.setFillColor(color);
    window.draw(flame);
}
