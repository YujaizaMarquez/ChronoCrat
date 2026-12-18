
#pragma once
#include <array>
#include "include/GameConfig.hpp"
#include "include/State.hpp"

class Menu : public State
{
private:
    // Fondo animado
    // Rectángulos de los botones
std::array<sf::RectangleShape, GameConfig::Menu::ButtonCount> buttons;

// Configurar los rectángulos
void initializeButtons();

// Saber qué botón está seleccionado
int getSelectedButton(sf::Vector2f mousePosition) const;

    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
        
    sf::Clock animationClock;
    float animationTimer = 0.f;

    int currentFrame = 0;

    void updateBackgroundScale();

public:
    Menu(sf::RenderWindow* window, Game* game);

    void update(float deltaTime) override;
    void handleEvent(sf::Event& event) override;
    void draw() override;
};
