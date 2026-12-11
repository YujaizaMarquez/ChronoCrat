#pragma once

#include "include/enemies/shared/Bullet.hpp"
#include "include/enemies/shared/Enemy.hpp"
#include "include/enemies/shared/EnemyFactory.hpp"
#include "include/Entity.hpp"
#include "include/Player.hpp"
#include "include/item/Item.hpp"
#include "include/levels/Level_present/Mask.hpp"
#include "include/levels/LevelState.hpp"

#include <SFML/Graphics.hpp>
#include <array.hpp>
#include <memory>
#include <optional>
#include <vector>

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

    struct FireProjectile
    {
        sf::CircleShape shape;
        float direction = 1.f;
        float remainingLifetime = 0.f;
    };

    Player player;


    sf::Texture tuboVirusTexture;

    std::unique_ptr<Mask> tapabocas;
    std::vector<sf::Sprite> tuboVirusSprites;

    int tuboVirusFrame = 0;

    float tuboVirusAnimationTimer = 0.f;
    float tuboVirusDamageTimer = 0.f;

    static constexpr int TotalObjectFrames = 5;
    static constexpr float ObjectAnimationSpeed = 0.10f;

    void initializeAnimatedObjects();
    void updateAnimatedObjects(float deltaTime);
    void updateVirusTubeHazard(float deltaTime);
    void drawAnimatedObjects();

    std::unique_ptr<Enemy> serpiente;

    void initializeSerpent(float scale);
    void updateSerpent(float deltaTime);

    EnemyFactory enemyFactory;

    Designar::DynArray<std::unique_ptr<Enemy>> enemies;
    Designar::DynArray<EnteringEnemy> enteringEnemies;
    Designar::DynArray<Bullet> playerBullets;
    std::vector<FireProjectile> fireProjectiles;
    Designar::DynArray<std::unique_ptr<Item>> worldWeapons;

    Designar::DynArray<sf::FloatRect> movementCollisionAreas;
    Designar::DynArray<sf::FloatRect> projectileCollisionAreas;

    sf::FloatRect worldBounds;

    int activeEncounterIndex = -1;
    bool levelCompleted = false;
    bool playerDefeated = false;
    int grayPotionCount = 0;
    int orangePotionCount = 0;

    void initializeCollisionAreas();
    void printMapCoordinates(const sf::Vector2i& pixelPosition) const;

    void updatePlayerWeapon(float deltaTime);
    void updateFireProjectiles(float deltaTime);
    void spawnFireProjectile();
    void usePotion();
    void drawPotionHud();
    void updateWorldWeapon(float deltaTime);
    void updatePlayerBullets(float deltaTime);

    bool collidesAt(const sf::Vector2f& position) const;

    void resolveMovement(
        Entity& entity,
        const sf::Vector2f& previousPosition,
        const std::optional<LevelArenaBounds>& activeArenaBounds);
};