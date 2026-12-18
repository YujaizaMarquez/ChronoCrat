#pragma once

#include "include/Player.hpp"
#include "include/State.hpp"
#include <SFML/Graphics.hpp>
#include <optional>
#include <string>

class ShopRoomState final : public State
{
public:
    ShopRoomState(sf::RenderWindow* window, Game* game);

    void update(float deltaTime) override;
    void handleEvent(sf::Event& event) override;
    void draw() override;

private:
    enum class InteractionTarget
    {
        None,
        Vendor,
        ExitDoor
    };

    Player player;
    sf::FloatRect walkableBounds;
    float wallFloorY = 0.f;
    sf::Vector2f exitDoorBase{0.f, 0.f};
    sf::Vector2f exitDoorSize{108.f, 172.f};
    sf::Vector2f vendorPosition{0.f, 0.f};
    sf::FloatRect counterBounds;
    InteractionTarget activeTarget = InteractionTarget::None;

    sf::Texture roomTexture;
    std::optional<sf::Sprite> roomSprite;
    bool hasCustomRoomSprite = false;

    sf::Texture vendorTexture;
    std::optional<sf::Sprite> vendorSprite;
    bool hasCustomVendorSprite = false;
    int vendorFrame = 0;
    float vendorAnimTimer = 0.f;
    float pulseTimer = 0.f;

    void tryLoadCustomAssets();
    void updateLayout(bool resetPlayerPosition);
    void clampPlayerToRoom();
    InteractionTarget findInteractionTarget() const;
    void openUpgradeShop();
    void exitToLobby();

    void drawRoom();
    void drawExitDoor(bool isHighlighted);
    void drawVendorAndCounter(bool isHighlighted);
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