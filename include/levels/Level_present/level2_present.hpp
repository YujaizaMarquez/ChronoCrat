#pragma once

#include "Bullet.hpp"
#include "Player.hpp"
#include "item/Weapon.hpp"
#include "levels/LevelState.hpp"

#include <optional>
#include <vector>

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
    struct SniperProjectile
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float remainingLifetime;
        bool homesIn;
    };

    Player player;
    Entity sniperTarget;
    sf::Texture sniperTexture;
    std::optional<sf::Sprite> sniperSprite;
    std::vector<SniperProjectile> sniperProjectiles;
    Designar::DynArray<Bullet> playerBullets;
    float sniperAnimationTimer = 0.f;
    float sniperShotTimer = 0.f;
    int sniperFrame = 0;
    int sniperShotsFired = 0;
    bool sniperActivated = false;
    bool playerDefeated = false;
    bool levelCompleted = false;

    void printMapCoordinates(const sf::Vector2i& pixelPosition) const;
    bool isInsideSniperCollisionArea(const sf::Vector2f& position) const;
    void updateSniper(float deltaTime);
    void fireSniperProjectile(float scale);
    void updateSniperProjectiles(float deltaTime);
    void drawSniperProjectiles();
    void updatePlayerWeapon(float deltaTime);
    void updatePlayerBullets(float deltaTime);
    void drawAmmoCounter(int ammo);
};
