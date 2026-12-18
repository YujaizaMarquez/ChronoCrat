#include "include/managers/Animation.hpp"
#include <cmath>
#include <stdexcept>

Animation::Animation(int width, int height)
    : frameWidth(width), frameHeight(height) {}

int Animation::findClipIndex(const std::string& name) const {
    for (size_t i = 0; i < clips.size(); ++i) {
        if (clips[i].name == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void Animation::applyTextureRect() {
    if (!targetSprite || currentClipIndex < 0) return;
    const auto& clip = clips[currentClipIndex];
    int left = currentFrame * frameWidth;
    int top  = clip.row * frameHeight;

    targetSprite->setTextureRect(sf::IntRect({left, top}, {frameWidth, frameHeight}));
}

void Animation::attachSprite(sf::Sprite& sprite) {
    targetSprite = &sprite;
    targetSprite->setOrigin({
        frameWidth / 2.f,
        static_cast<float>(frameHeight)
    });
    targetSprite->setTextureRect(sf::IntRect({0, 0}, {frameWidth, frameHeight}));
}

void Animation::setFrameSize(int width, int height) {
    frameWidth = width;
    frameHeight = height;
    if (targetSprite) {
        targetSprite->setOrigin({
            frameWidth / 2.f,
            static_cast<float>(frameHeight)
        });
        applyTextureRect();
    }
}

void Animation::addClip(const std::string& name, int row, int frames, float duration, bool loop) {
    int idx = findClipIndex(name);
    if (idx != -1) {
        clips[idx] = {name, row, frames, duration, loop};
    } else {
        clips.append({name, row, frames, duration, loop});
    }
}

void Animation::loadFromJson(const nlohmann::json& animJson) {
    for (auto it = animJson.begin(); it != animJson.end(); ++it) {
        const auto& val = it.value();
        addClip(
            it.key(),
            val.value("row", 0),
            val.value("frames", 1),
            val.value("duration", 0.12f),
            val.value("loop", true)
        );
    }
}

void Animation::play(const std::string& name, bool forceRestart) {
    int idx = findClipIndex(name);
    if (idx == -1) return;
    if (currentClipIndex == idx && !forceRestart) return;

    currentClipIndex = idx;
    currentClipName = name;
    currentFrame = 0;
    timer = 0.f;
    finished = false;
    applyTextureRect();
}

void Animation::setCurrentFrame(int frame) {
    if (currentClipIndex < 0) {
        throw std::logic_error("No hay una animacion activa");
    }

    if (frame < 0 || frame >= clips[currentClipIndex].frameCount) {
        throw std::out_of_range("El cuadro no pertenece a la animacion activa");
    }

    currentFrame = frame;
    timer = 0.f;
    finished = false;
    applyTextureRect();
}

void Animation::setFacingRight(bool right) {
    facingRight = right;
    if (!targetSprite) return;
    sf::Vector2f scale = targetSprite->getScale();
    float absX = std::abs(scale.x);
    targetSprite->setScale({facingRight ? absX : -absX, scale.y});
}

void Animation::update(float dt) {
    if (!targetSprite || currentClipIndex < 0 || finished) return;

    const auto& clip = clips[currentClipIndex];
    timer += dt;

    if (timer >= clip.frameDuration) {
        timer -= clip.frameDuration;
        if (currentFrame + 1 < clip.frameCount) {
            currentFrame++;
        } else {
            if (clip.loop) {
                currentFrame = 0;
            } else {
                finished = true;
            }
        }
        applyTextureRect();
    }
}

bool Animation::hasClip(const std::string& name) const {
    return findClipIndex(name) != -1;
}

bool Animation::isCurrentClipLooping() const {
    return currentClipIndex >= 0 && clips[currentClipIndex].loop;
}

bool Animation::isFinished() const {
    return finished;
}

const std::string& Animation::getCurrentClip() const {
    return currentClipName;
}