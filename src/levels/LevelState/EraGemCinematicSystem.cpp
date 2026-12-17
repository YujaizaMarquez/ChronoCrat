#include "include/levels/LevelState/EraGemCinematicSystem.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

EraGemRenderState EraGemCinematicSystem::getRenderState() const
{
    EraGemRenderState state;
    state.fragmentSpawned = fragmentSpawned;
    state.fragmentCollected = fragmentCollected;
    state.fragmentEra = fragmentEra;
    state.fragmentPosition = fragmentPosition;
    state.fragmentPulseTimer = fragmentPulseTimer;
    state.phase = phase;
    state.cinematicTimer = cinematicTimer;
    state.portalAnimationTimer = portalAnimationTimer;
    state.flashAlpha = flashAlpha;
    state.cinematicCenter = cinematicCenter;
    state.collectedCount = collectedCount;
    return state;
}

void EraGemCinematicSystem::spawnFragment(
    LevelEra era,
    const sf::Vector2f& position,
    float requestedPickupRadius,
    std::function<void()> onCollected)
{
    if (fragmentSpawned)
    {
        return;
    }

    fragmentSpawned = true;
    fragmentCollected = false;
    fragmentEra = era;
    fragmentPosition = position;
    pickupRadius = std::max(24.f, requestedPickupRadius);
    fragmentPulseTimer = 0.f;
    onFragmentCollected = std::move(onCollected);
}

bool EraGemCinematicSystem::hasFragment() const
{
    return fragmentSpawned;
}

LevelEra EraGemCinematicSystem::getFragmentEra() const
{
    return fragmentEra;
}

bool EraGemCinematicSystem::updateFragment(
    float deltaTime,
    const sf::Vector2f& playerPosition)
{
    if (!fragmentSpawned || fragmentCollected)
    {
        return false;
    }

    fragmentPulseTimer += std::max(0.f, deltaTime);
    constexpr float RevealDuration = 0.90f;
    if (fragmentPulseTimer < RevealDuration)
    {
        return false;
    }

    const sf::Vector2f difference = playerPosition - fragmentPosition;
    const float distanceSquared =
        difference.x * difference.x + difference.y * difference.y;
    if (distanceSquared > pickupRadius * pickupRadius)
    {
        return false;
    }

    fragmentCollected = true;
    if (onFragmentCollected)
    {
        auto callback = std::move(onFragmentCollected);
        onFragmentCollected = nullptr;
        callback();
    }
    return true;
}

void EraGemCinematicSystem::beginCollectionCinematic(
    bool allThreeCollected,
    int numberCollected,
    const sf::Vector2f& playerPosition,
    const sf::Vector2f& cameraSize,
    const sf::FloatRect& worldBounds)
{
    collectedCount = numberCollected;
    const float horizontalPadding =
        std::min(cameraSize.x * 0.5f * 0.45f, 220.f);
    const float portalX = std::clamp(
        playerPosition.x,
        worldBounds.position.x + horizontalPadding,
        worldBounds.position.x + worldBounds.size.x - horizontalPadding);
    portalGroundPosition = {portalX, playerPosition.y};
    cinematicCenter = {portalX, playerPosition.y - 120.f};
    cinematicTimer = 0.f;
    portalAnimationTimer = 0.f;
    flashAlpha = 0.f;

    phase = allThreeCollected
        ? EraGemCinematicPhase::Orbiting
        : EraGemCinematicPhase::FragmentAcquired;
}

bool EraGemCinematicSystem::isCinematicActive() const
{
    return phase != EraGemCinematicPhase::None && phase != EraGemCinematicPhase::PortalOpen;
}

bool EraGemCinematicSystem::isPortalOpen() const
{
    return phase == EraGemCinematicPhase::PortalOpen;
}

bool EraGemCinematicSystem::isPlayerNearPortal(
    const sf::Vector2f& playerPosition) const
{
    if (!isPortalOpen())
    {
        return false;
    }

    const sf::Vector2f difference = playerPosition - portalGroundPosition;
    constexpr float PortalEnterRadius = 150.f;
    return (difference.x * difference.x + difference.y * difference.y) <=
           PortalEnterRadius * PortalEnterRadius;
}

const sf::Vector2f& EraGemCinematicSystem::getPortalCenter() const
{
    return cinematicCenter;
}

EraGemCinematicSystem::Event
EraGemCinematicSystem::updateCinematic(float deltaTime)
{
    if (!isCinematicActive())
    {
        return Event::None;
    }

    const float dt = std::min(std::max(0.f, deltaTime), 0.05f);
    cinematicTimer += dt;
    portalAnimationTimer += dt;

    if (phase == EraGemCinematicPhase::FragmentAcquired)
    {
        if (cinematicTimer <= 0.25f)
        {
            flashAlpha = (cinematicTimer / 0.25f) * 170.f;
        }
        else if (cinematicTimer <= 0.75f)
        {
            flashAlpha =
                (1.f - (cinematicTimer - 0.25f) / 0.50f) * 170.f;
        }
        else
        {
            flashAlpha = 0.f;
        }

        if (cinematicTimer >= 2.10f)
        {
            phase = EraGemCinematicPhase::None;
            cinematicTimer = 0.f;
            flashAlpha = 0.f;
            return Event::FragmentVictoryReady;
        }
        return Event::None;
    }

    if (phase == EraGemCinematicPhase::Orbiting)
    {
        if (cinematicTimer >= 1.75f)
        {
            phase = EraGemCinematicPhase::Merging;
            cinematicTimer = 0.f;
        }
        return Event::None;
    }

    if (phase == EraGemCinematicPhase::Merging)
    {
        const float progress =
            std::clamp(cinematicTimer / 0.80f, 0.f, 1.f);
        flashAlpha = progress > 0.60f
            ? ((progress - 0.60f) / 0.40f) * 255.f
            : 0.f;

        if (cinematicTimer >= 0.80f)
        {
            phase = EraGemCinematicPhase::WhiteFlash;
            cinematicTimer = 0.f;
            flashAlpha = 255.f;
        }
        return Event::None;
    }

    if (phase == EraGemCinematicPhase::WhiteFlash)
    {
        if (cinematicTimer <= 0.30f)
        {
            flashAlpha = 255.f;
        }
        else
        {
            const float fadeProgress = std::clamp(
                (cinematicTimer - 0.30f) / 0.85f,
                0.f,
                1.f);
            flashAlpha = (1.f - fadeProgress) * 255.f;
        }

        if (cinematicTimer >= 1.15f)
        {
            phase = EraGemCinematicPhase::PortalOpen;
            cinematicTimer = 0.f;
            flashAlpha = 0.f;
        }
    }

    return Event::None;
}

void EraGemCinematicSystem::updatePortalAnimation(float deltaTime)
{
    if (isPortalOpen())
    {
        portalAnimationTimer +=
            std::min(std::max(0.f, deltaTime), 0.05f);
    }
}

