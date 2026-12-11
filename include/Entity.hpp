#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "include/managers/Animation.hpp"
#include "include/GameConfig.hpp"
#include "include/json.hpp"
#include "include/managers/Savemanager.hpp"
#include <memory>
#include <unordered_map>

class Entity {
private:
    struct AnimationSource {
        std::string texturePath;
        int frameWidth;
        int frameHeight;
    };

    std::string id = GameConfig::Entity::DefaultId;
    std::string name = GameConfig::Entity::DefaultName;
    int hp = GameConfig::Entity::DefaultHealth;
    int maxHp = GameConfig::Entity::DefaultHealth;
    int attackDamage = GameConfig::Entity::DefaultAttackDamage;
    float speed = GameConfig::Entity::DefaultSpeed;
    bool facingRight = true;

    sf::Vector2f position = {
        GameConfig::Entity::InitialX,
        GameConfig::Entity::InitialY
    };
    sf::Texture texture;
    sf::Sprite sprite;
    Animation anim;
    std::string baseTexturePath;
    std::string activeTexturePath;
    int activeFrameWidth = GameConfig::Animation::DefaultFrameWidth;
    int activeFrameHeight = GameConfig::Animation::DefaultFrameHeight;
    std::unordered_map<std::string, AnimationSource> animationSources;
    std::unordered_map<std::string, std::unique_ptr<sf::Texture>> animationTextures;

    void useAnimationSource(const AnimationSource& source);

protected:
    void clearAnimationSources();

public:
    Entity();
    virtual ~Entity() = default;

    bool loadFromJson(const std::string& jsonPath);
    bool loadSpriteSheet(
        const std::string& texturePath,
        int frameWidth = 0,
        int frameHeight = 0);
    void addAnimationClip(
        const std::string& name,
        int row,
        int frames,
        float duration,
        bool loop);
    bool isAnimationFinished() const;
    bool hasAnimationClip(const std::string& clipName) const;
    void playMovementAnimation(bool moving);
    void move(const sf::Vector2f& direction, float dt);
    void setVisualScale(float scale);
    void setFacingRight(bool right);
    bool isFacingRight() const;
    void playAnimation(const std::string& clipName, bool forceRestart = false);
    void setAnimationFrame(int frame);

    virtual void update(float dt);
    virtual void draw(sf::RenderWindow& window);

    void setPosition(const sf::Vector2f& pos);
    const sf::Vector2f& getPosition() const;

    virtual void setHp(int newHp);
    int getHp() const;
    int getMaxHp() const;
    void setMaxHp(int newMaxHp);
    const std::string& getId() const;
    SaveData exportSaveData(const std::string& currentEra, int levelId) const;
    void importSaveData(const SaveData& data);
};