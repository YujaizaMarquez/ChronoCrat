#pragma once

#include "Bullet.hpp"
#include "Enemy.hpp"
#include "EnemyFactory.hpp"
#include "Entity.hpp"
#include "Player.hpp"
#include "item/Item.hpp"
#include "levels/Level_present/Mask.hpp"
#include "levels/LevelState.hpp"

#include <SFML/Graphics.hpp>
#include <array.hpp>
#include <memory>
#include <optional>

class Game;

class Level2 : public LevelState
{
public:
    static constexpr float MinWalkableY = 870.f;
    static constexpr float MaxWalkableY = 1080.f;

    Level2(sf::RenderWindow* window, Game* game);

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
    struct EnteringEnemy
    {
        Enemy* enemy = nullptr;
        sf::Vector2f target;
    };

    Player player;


    sf::Texture tuboVirusTexture;

    std::unique_ptr<Mask> tapabocas;
    std::optional<sf::Sprite> tuboVirusSprite;

    int tuboVirusFrame = 0;

    float tuboVirusAnimationTimer = 0.f;

    static constexpr int TotalObjectFrames = 5;
    static constexpr float ObjectAnimationSpeed = 0.10f;

    void initializeAnimatedObjects();
    void updateAnimatedObjects(float deltaTime);
    void drawAnimatedObjects();

    std::unique_ptr<Enemy> serpiente;
    float maskTimeRemaining = 0.f;

    void initializeSerpent(float scale);
    void updateSerpent(float deltaTime);

    EnemyFactory enemyFactory;

    Designar::DynArray<std::unique_ptr<Enemy>> enemies;
    Designar::DynArray<EnteringEnemy> enteringEnemies;
    Designar::DynArray<Bullet> playerBullets;
    Designar::DynArray<std::unique_ptr<Item>> worldWeapons;

    Designar::DynArray<sf::FloatRect> movementCollisionAreas;
    Designar::DynArray<sf::FloatRect> projectileCollisionAreas;

    sf::FloatRect worldBounds;

    int activeEncounterIndex = -1;
    bool playerDefeated = false;

    void initializeCollisionAreas();
    void printMapCoordinates(const sf::Vector2i& pixelPosition) const;

    void updatePlayerWeapon(float deltaTime);
    void updateWorldWeapon(float deltaTime);
    void updatePlayerBullets(float deltaTime);

    bool collidesAt(const sf::Vector2f& position) const;

    void resolveMovement(
        Entity& entity,
        const sf::Vector2f& previousPosition,
        const std::optional<LevelArenaBounds>& activeArenaBounds);
};