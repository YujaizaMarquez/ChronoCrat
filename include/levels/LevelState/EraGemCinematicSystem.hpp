#pragma once

#include "include/GameConfig.hpp"
#include "include/levels/LevelTree.hpp"
#include "include/levels/LevelState/EraGemRenderState.hpp"
#include <SFML/Graphics.hpp>
#include <functional>

class EraGemCinematicSystem
{
public:
    enum class Event
    {
        None,
        FragmentVictoryReady
    };

    void spawnFragment(
        LevelEra era,
        const sf::Vector2f& position,
        float pickupRadius,
        std::function<void()> onCollected);
    bool hasFragment() const;
    LevelEra getFragmentEra() const;
    bool updateFragment(
        float deltaTime,
        const sf::Vector2f& playerPosition);
    void beginCollectionCinematic(
        bool allThreeCollected,
        int collectedCount,
        const sf::Vector2f& playerPosition,
        const sf::Vector2f& cameraSize,
        const sf::FloatRect& worldBounds);

    bool isCinematicActive() const;
    bool isPortalOpen() const;
    bool isPlayerNearPortal(const sf::Vector2f& playerPosition) const;
    const sf::Vector2f& getPortalCenter() const;
    EraGemRenderState getRenderState() const;
    Event updateCinematic(float deltaTime);
    void updatePortalAnimation(float deltaTime);

private:
    bool fragmentSpawned = false;
    bool fragmentCollected = false;
    LevelEra fragmentEra = LevelEra::None;
    sf::Vector2f fragmentPosition{0.f, 0.f};
    float pickupRadius = GameConfig::Gem::PickupRadius;
    float fragmentPulseTimer = 0.f;
    std::function<void()> onFragmentCollected;

    EraGemCinematicPhase phase = EraGemCinematicPhase::None;
    float cinematicTimer = 0.f;
    float portalAnimationTimer = 0.f;
    float flashAlpha = 0.f;
    sf::Vector2f cinematicCenter{0.f, 0.f};
    sf::Vector2f portalGroundPosition{0.f, 0.f};
    int collectedCount = 0;
};
