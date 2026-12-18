#pragma once

#include "include/managers/Savemanager.hpp"
#include "include/State.hpp"
#include <SFML/Graphics.hpp>
#include <array>
#include <string>

class SaveSlotState final : public State
{
public:
    enum class Mode
    {
        Save,
        Load,
        Delete
    };

    SaveSlotState(
        sf::RenderWindow* window,
        Game* game,
        State& backgroundState,
        Mode mode);

    void update(float deltaTime) override;
    void handleEvent(sf::Event& event) override;
    void draw() override;

private:
    struct SlotPreview
    {
        bool occupied = false;
        std::string title;
        std::string subtitle;
    };

    State& backgroundState;
    Mode mode;
    std::array<SlotPreview, SaveManager::SlotCount> previews;
    std::array<sf::RectangleShape, SaveManager::SlotCount + 1> buttons;
    int selectedIndex = 0;
    int pendingDeleteSlot = -1;
    std::string feedbackMessage;
    sf::Color feedbackColor{130, 230, 150};

    void refreshSlotPreviews();
    void updateLayout();
    int getHoveredButton(const sf::Vector2f& mousePosition) const;
    void activateButton(int index);
    void drawPixelText(
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);
};