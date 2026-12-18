#pragma once

#include "include/Player.hpp"
#include "include/State.hpp"
#include "include/levels/LevelTree.hpp"
#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <vector>

class LobbyState final : public State
{
public:
    LobbyState(sf::RenderWindow* window, Game* game);

    void update(float deltaTime) override;
    void handleEvent(sf::Event& event) override;
    void draw() override;

private:
    enum class PortalKind
    {
        Era,
        FinalBoss,
        MapTerminal,
        Shop
    };

    struct DoorZone
    {
        PortalKind kind;
        LevelEra era = LevelEra::None;
        sf::Vector2f basePosition{0.f, 0.f}; // Centro inferior de la puerta (en la línea del piso)
        sf::Vector2f doorSize{116.f, 178.f};
        float interactWidth = 110.f;
        float interactDepth = 115.f;
        sf::Color themeColor{255, 255, 255};
        std::string title;
    };

    Player player;
    std::vector<DoorZone> doors;
    sf::FloatRect walkableBounds;
    float wallFloorY = 0.f;
    int activeDoorIndex = -1;
    float pulseTimer = 0.f;
    float mapDoorRevealTimer = 0.f;

    sf::Texture roomTexture;
    std::optional<sf::Sprite> roomSprite;
    bool hasCustomRoomSprite = false;

    std::string feedbackMessage;
    sf::Color feedbackColor{235, 235, 235};
    float feedbackTimer = 0.f;

    void tryLoadCustomBackground();
    void updateLayout(bool resetPlayerPosition);
    void clampPlayerToRoom();
    int findNearestDoor() const;
    void interactWithDoor(const DoorZone& door);
    void setFeedback(const std::string& message, const sf::Color& color);

    std::string getDoorSubtitle(const DoorZone& door) const;
    bool isDoorAvailable(const DoorZone& door) const;
    bool isDoorCompleted(const DoorZone& door) const;
    bool isDoorVisible(const DoorZone& door) const;

    void drawRoom();
    void drawDoor(const DoorZone& door, bool isHighlighted);
    void drawMapDoorRevealEffect(const DoorZone& door);
    void drawHud();
    void drawPixelText(
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);
    void drawPixelTextLeft(
        const std::string& text,
        const sf::Vector2f& topLeft,
        float pixelSize,
        const sf::Color& color);
};