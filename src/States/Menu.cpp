#include "include/Game.hpp"
#include "include/States/Menu.hpp"
#include "include/States/SettingsState.hpp"
#include <stdexcept>
#include <string>
#include "include/States/SaveSlotState.hpp"
#include "include/States/VideoIntroState.hpp"
#include <memory>

Menu::Menu(sf::RenderWindow* window, Game* game)
    : State(window, game),
      backgroundSprite(backgroundTexture)
{
    // 1. Cargar spritesheet del fondo
    if (!backgroundTexture.loadFromFile(GameConfig::Menu::BackgroundPath))
    {
        throw std::runtime_error(
            std::string("No se pudo cargar ") + GameConfig::Menu::BackgroundPath
        );
    }

    const sf::Vector2u textureSize = backgroundTexture.getSize();

    // Comprobar que existan los cuatro frames
    if (textureSize.x <
        GameConfig::Menu::FrameWidth * GameConfig::Menu::FrameCount)
    {
        throw std::runtime_error(
            "El spritesheet debe tener al menos " +
            std::to_string(
                GameConfig::Menu::FrameWidth * GameConfig::Menu::FrameCount) +
            " pixeles de ancho"
        );
    }

    if (textureSize.x !=
        GameConfig::Menu::FrameWidth * GameConfig::Menu::FrameCount)
    {
        throw std::runtime_error(
            "El ancho del spritesheet debe ser exactamente " +
            std::to_string(
                GameConfig::Menu::FrameWidth * GameConfig::Menu::FrameCount) +
            " pixeles"
        );
    }

    backgroundTexture.setSmooth(false);

    // Mostrar inicialmente el primer frame
    backgroundSprite.setTextureRect(
        sf::IntRect(
            {0, 0},
            {
                GameConfig::Menu::FrameWidth,
                static_cast<int>(textureSize.y)
            }
        )
    );

    updateBackgroundScale();

    initializeButtons();

    if (game != nullptr)
    {
        game->getAudioManager().playMusic("menu");
    }
}


// Ajustar fondo al tamaño de la ventana
void Menu::updateBackgroundScale()
{
    const sf::Vector2u textureSize = backgroundTexture.getSize();
    const sf::Vector2u windowSize = window->getSize();

    backgroundSprite.setScale({
        static_cast<float>(windowSize.x) / GameConfig::Menu::FrameWidth,
        static_cast<float>(windowSize.y) / textureSize.y
    });      
}


// Actualizar la animación del fondo
void Menu::update(float deltaTime)
{
    // Animación del fondo
    animationTimer += deltaTime;

    if (animationTimer >= GameConfig::Menu::FrameDuration)
    {
        animationTimer -= GameConfig::Menu::FrameDuration;

        currentFrame =
            (currentFrame + 1) % GameConfig::Menu::FrameCount;

        const sf::Vector2u textureSize = backgroundTexture.getSize();

        backgroundSprite.setTextureRect(
            sf::IntRect(
                {currentFrame * GameConfig::Menu::FrameWidth, 0},
                {
                    GameConfig::Menu::FrameWidth,
                    static_cast<int>(textureSize.y)
                }
            )
        );
    }

}


// Procesar eventos
void Menu::handleEvent(sf::Event& event)
{

    if (game != nullptr && game->processCheatEvent(event))
    {
        return;
    }

    if (const auto* resized =
        event.getIf<sf::Event::Resized>())
    {
        updateBackgroundScale();
        initializeButtons();
    }

    if (const auto* mouseEvent =
        event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (mouseEvent->button == sf::Mouse::Button::Left)
        {
            const sf::Vector2f mousePosition = {
                static_cast<float>(mouseEvent->position.x),
                static_cast<float>(mouseEvent->position.y)
            };

            const int selected = getSelectedButton(mousePosition);
            if (selected >= 0 && game != nullptr)
            {
                game->getAudioManager().playEffect("jump");
            }
            if (selected == 0 && game != nullptr)
            {
                game->pushState(std::make_shared<VideoIntroState>(
                    window,
                    game));
            }
            else if (selected == 1 && game != nullptr)
            {
                game->pushState(std::make_shared<SaveSlotState>(
                    window,
                    game,
                    *this,
                    SaveSlotState::Mode::Load));
            }
            else if (selected == 2 && game != nullptr)
            {
                game->pushState(std::make_shared<SettingsState>(
                    window,
                    game,
                    *this));
            }
        }
    }
}
void Menu::initializeButtons()
{
    const sf::Vector2u windowSize = window->getSize();
    const float scaleX =
        static_cast<float>(windowSize.x) / GameConfig::Menu::ReferenceWidth;
    const float scaleY =
        static_cast<float>(windowSize.y) / GameConfig::Menu::ReferenceHeight;
    const auto configureButton = [&](std::size_t index,
                                     const GameConfig::Menu::ButtonLayout& layout)
    {
        buttons[index].setPosition({layout.x * scaleX, layout.y * scaleY});
        buttons[index].setSize({
            layout.width * scaleX,
            layout.height * scaleY
        });

        // Interior transparente
        buttons[index].setFillColor(sf::Color::Transparent);

        // Contorno negro
        buttons[index].setOutlineColor(sf::Color::Black);
        buttons[index].setOutlineThickness(
            GameConfig::Menu::ButtonOutlineThickness);
    };
    configureButton(0, GameConfig::Menu::NewGameButton);
    configureButton(1, GameConfig::Menu::ContinueButton);
    configureButton(2, GameConfig::Menu::ExitButton);
}
int Menu::getSelectedButton(sf::Vector2f mousePosition) const
{
    for (std::size_t i = 0; i < GameConfig::Menu::ButtonCount; ++i)
    {
        if (buttons[i].getGlobalBounds().contains(mousePosition))
        {
            return static_cast<int>(i);
        }
    }

    return -1;
}

// Dibujar menú
void Menu::draw()
{
    // Fondo animado
    window->draw(backgroundSprite);
     // Dibujar los tres botones
    for (std::size_t i = 0; i < GameConfig::Menu::ButtonCount; ++i)
    {
        window->draw(buttons[i]);
    }

    if (game != nullptr && game->areAllLevelsUnlocked())
    {
        sf::CircleShape cheatIndicator(10.f);
        cheatIndicator.setPosition({18.f, 18.f});
        cheatIndicator.setFillColor(sf::Color(255, 215, 60));
        cheatIndicator.setOutlineThickness(2.f);
        cheatIndicator.setOutlineColor(sf::Color::Black);
        window->draw(cheatIndicator);
    }
}
