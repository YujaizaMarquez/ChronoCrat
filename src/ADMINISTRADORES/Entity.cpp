#include "include/Entity.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>

Entity::Entity()
    : sprite(texture),
      anim(GameConfig::Animation::DefaultFrameWidth,
           GameConfig::Animation::DefaultFrameHeight) {}

bool Entity::loadFromJson(const std::string& jsonPath) {
    try {
        std::ifstream file(jsonPath);
        if (!file.is_open()) {
            std::cerr << "[Entity] No se pudo abrir el archivo: " << jsonPath << "\n";
            return false;
        }

        nlohmann::json j;
        file >> j;

        id = j.value("id", std::string(GameConfig::Entity::DefaultId));
        name = j.value("name", std::string(GameConfig::Entity::DefaultName));
        maxHp = j.value("maxHp", GameConfig::Entity::DefaultHealth);
        hp = maxHp;
        attackDamage = j.value("attack", GameConfig::Entity::DefaultAttackDamage);
        speed = j.value("speed", GameConfig::Entity::DefaultSpeed);

        int fw = j.value("frameWidth", GameConfig::Animation::DefaultFrameWidth);
        int fh = j.value("frameHeight", GameConfig::Animation::DefaultFrameHeight);
        anim = Animation(fw, fh);
        animationSources.clear();
        animationTextures.clear();
        baseTexturePath.clear();
        activeTexturePath.clear();
        activeFrameWidth = fw;
        activeFrameHeight = fh;

        std::string texPath = j.value("spriteSheet", "");
        if (!texPath.empty()) {
            if (!texture.loadFromFile(texPath)) {
                std::cerr << "[Entity] Error al cargar textura: " << texPath << "\n";
                return false;
            }
            texture.setSmooth(false);
            sprite.setTexture(texture, true);
            baseTexturePath = texPath;
            activeTexturePath = texPath;
            anim.attachSprite(sprite);
        }

        if (j.contains("animations")) {
            anim.loadFromJson(j["animations"]);
            for (auto it = j["animations"].begin();
                 it != j["animations"].end();
                 ++it) {
                const auto& animation = it.value();
                animationSources[it.key()] = {
                    animation.value("spriteSheet", texPath),
                    animation.value("frameWidth", fw),
                    animation.value("frameHeight", fh)
                };
            }
            playAnimation("idle", true);
        }

        sprite.setPosition(position);
        return true;
    } catch (const std::exception& e) {
        std::cerr << "[Entity] Error leyendo JSON: " << e.what() << "\n";
        return false;
    }
}

bool Entity::loadSpriteSheet(
    const std::string& texturePath,
    int frameWidth,
    int frameHeight) {
    if (!texture.loadFromFile(texturePath)) {
        std::cerr << "[Entity] Error al cargar textura: " << texturePath << "\n";
        return false;
    }
    texture.setSmooth(false);

    if (frameWidth > 0 && frameHeight > 0) {
        anim.setFrameSize(frameWidth, frameHeight);
        activeFrameWidth = frameWidth;
        activeFrameHeight = frameHeight;
    }

    sprite.setTexture(texture, true);
    baseTexturePath = texturePath;
    activeTexturePath = texturePath;
    anim.attachSprite(sprite);
    return true;
}

void Entity::useAnimationSource(const AnimationSource& source) {
    if (source.texturePath.empty()) {
        return;
    }

    if (activeTexturePath != source.texturePath) {
        if (source.texturePath == baseTexturePath) {
            sprite.setTexture(texture, true);
        } else {
            auto textureIt = animationTextures.find(source.texturePath);
            if (textureIt == animationTextures.end()) {
                auto animationTexture = std::make_unique<sf::Texture>();
                if (!animationTexture->loadFromFile(source.texturePath)) {
                    throw std::runtime_error(
                        "[Entity] Error al cargar textura: " +
                        source.texturePath);
                }
                animationTexture->setSmooth(false);
                textureIt = animationTextures.emplace(
                    source.texturePath,
                    std::move(animationTexture)).first;
            }
            sprite.setTexture(*textureIt->second, true);
        }

        activeTexturePath = source.texturePath;
        anim.attachSprite(sprite);
        activeFrameWidth = 0;
        activeFrameHeight = 0;
    }

    if (activeFrameWidth != source.frameWidth ||
        activeFrameHeight != source.frameHeight) {
        anim.setFrameSize(source.frameWidth, source.frameHeight);
        activeFrameWidth = source.frameWidth;
        activeFrameHeight = source.frameHeight;
    }
}

void Entity::clearAnimationSources() {
    animationSources.clear();
}

void Entity::addAnimationClip(
    const std::string& name,
    int row,
    int frames,
    float duration,
    bool loop) {
    anim.addClip(name, row, frames, duration, loop);
}

bool Entity::isAnimationFinished() const {
    return anim.isFinished();
}

bool Entity::hasAnimationClip(const std::string& clipName) const {
    return anim.hasClip(clipName);
}

void Entity::playMovementAnimation(bool moving) {
    const std::string& currentClip = anim.getCurrentClip();
    if (currentClip.empty() ||
        currentClip == "idle" ||
        currentClip == "walk" ||
        anim.isCurrentClipLooping() ||
        anim.isFinished()) {
        playAnimation(moving ? "walk" : "idle");
    }
}

void Entity::move(const sf::Vector2f& direction, float dt) {
    if (direction.x != 0.f || direction.y != 0.f) {
        position.x += direction.x * speed * dt;
        position.y += direction.y * speed * dt;
        sprite.setPosition(position);

        if (direction.x > 0.f) setFacingRight(true);
        else if (direction.x < 0.f) setFacingRight(false);

        playMovementAnimation(true);
    } else {
        playMovementAnimation(false);
    }
}

void Entity::setFacingRight(bool right) {
    facingRight = right;
    anim.setFacingRight(right);
}

bool Entity::isFacingRight() const {
    return facingRight;
}

void Entity::setVisualScale(float scale) {
    sprite.setScale({scale, scale});
}

void Entity::playAnimation(const std::string& clipName, bool forceRestart) {
    const auto sourceIt = animationSources.find(clipName);
    if (sourceIt != animationSources.end()) {
        useAnimationSource(sourceIt->second);
    }
    anim.play(clipName, forceRestart);
}

void Entity::setAnimationFrame(int frame) {
    anim.setCurrentFrame(frame);
}

void Entity::update(float dt) {
    anim.update(dt);
    sprite.setPosition(position);
}

void Entity::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

void Entity::setPosition(const sf::Vector2f& pos) {
    position = pos;
    sprite.setPosition(position);
}

const sf::Vector2f& Entity::getPosition() const {
    return position;
}

void Entity::setHp(int newHp) {
    hp = (newHp < 0) ? 0 : (newHp > maxHp ? maxHp : newHp);
}

int Entity::getHp() const {
    return hp;
}

int Entity::getMaxHp() const {
    return maxHp;
}

void Entity::setMaxHp(int newMaxHp) {
    maxHp = std::max(1, newMaxHp);
    hp = std::min(hp, maxHp);
}

const std::string& Entity::getId() const {
    return id;
}
SaveData Entity::exportSaveData(const std::string& currentEra, int levelId) const {
    SaveData data;
    data.currentEra = currentEra;
    data.levelId = levelId;
    data.characterId = id;
    data.currentHp = hp;
    data.maxHp = maxHp;
    data.position = position;
    return data;
}

void Entity::importSaveData(const SaveData& data) {
    id = data.characterId;
    maxHp = data.maxHp;
    setHp(data.currentHp);
    setPosition(data.position);
}