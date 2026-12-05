#pragma once

#include "Player.hpp"
#include "levels/LevelState.hpp"

class Level2Present final : public LevelState
{
public:
    Level2Present(sf::RenderWindow* window, Game* game);

protected:
    Player& getPlayer() override;
    sf::Vector2f getPlayerPosition() const override;
    void handleLevelEvent(sf::Event& event) override;
    void updateLevel(
        float deltaTime,
        bool movementBlocked,
        std::optional<LevelArenaBounds> activeArenaBounds) override;
    void drawWorld() override;
    void drawHud() override;
    void spawnEncounter(
        int encounterIndex,
        const LevelEncounter& encounter) override;

private:
    Player player;
    bool playerDefeated = false;
    bool levelCompleted = false;

    void printMapCoordinates(const sf::Vector2i& pixelPosition) const;
};
