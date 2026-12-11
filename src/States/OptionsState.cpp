#include "include/States/OptionsState.hpp"
#include "include/Game.hpp"
#include "include/levels/LevelState.hpp"
#include <algorithm>
#include <cctype>
#include <cstdint>

namespace
{
const std::uint8_t* getPauseGlyph(char rawChar)
{
    const char character = static_cast<char>(
        std::toupper(static_cast<unsigned char>(rawChar)));
    static constexpr std::uint8_t A[7] = {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t B[7] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t C[7] = {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E};
    static constexpr std::uint8_t E[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t I[7] = {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t L[7] = {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t M[7] = {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t N[7] = {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t O[7] = {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t P[7] = {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10};
    static constexpr std::uint8_t R[7] = {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11};
    static constexpr std::uint8_t S[7] = {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E};
    static constexpr std::uint8_t T[7] = {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
    static constexpr std::uint8_t U[7] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t V[7] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04};
    static constexpr std::uint8_t Y[7] = {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04};
    static constexpr std::uint8_t SPACE[7] = {0, 0, 0, 0, 0, 0, 0};

    switch (character)
    {
        case 'A': return A;
        case 'B': return B;
        case 'C': return C;
        case 'E': return E;
        case 'I': return I;
        case 'L': return L;
        case 'M': return M;
        case 'N': return N;
        case 'O': return O;
        case 'P': return P;
        case 'R': return R;
        case 'S': return S;
        case 'T': return T;
        case 'U': return U;
        case 'V': return V;
        case 'Y': return Y;
        default: return SPACE;
    }
}
}

OptionsState::OptionsState(
    sf::RenderWindow* window,
    Game* game,
    LevelState& pausedLevel)
    : State(window, game),
      pausedLevel(pausedLevel)
{
    updateLayout();
}

void OptionsState::update(float)
{
    updateHover();
}

void OptionsState::handleEvent(sf::Event& event)
{
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
    {
        if (keyPressed->code == sf::Keyboard::Key::Escape)
        {
            activateButton(0);
            return;
        }
        if (keyPressed->code == sf::Keyboard::Key::Up ||
            keyPressed->code == sf::Keyboard::Key::W)
        {
            selectedButton =
                (selectedButton + static_cast<int>(buttons.size()) - 1) %
                static_cast<int>(buttons.size());
            return;
        }
        if (keyPressed->code == sf::Keyboard::Key::Down ||
            keyPressed->code == sf::Keyboard::Key::S)
        {
            selectedButton =
                (selectedButton + 1) % static_cast<int>(buttons.size());
            return;
        }
        if (keyPressed->code == sf::Keyboard::Key::Enter ||
            keyPressed->code == sf::Keyboard::Key::Space)
        {
            activateButton(selectedButton);
            return;
        }
    }

    if (event.is<sf::Event::Resized>())
    {
        updateLayout();
        return;
    }

    const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
    if (mouseEvent == nullptr ||
        mouseEvent->button != sf::Mouse::Button::Left)
    {
        return;
    }

    const int clickedButton = getSelectedButton({
        static_cast<float>(mouseEvent->position.x),
        static_cast<float>(mouseEvent->position.y)
    });
    if (clickedButton >= 0)
    {
        activateButton(clickedButton);
    }
}

void OptionsState::activateButton(int index)
{
    if (game == nullptr)
    {
        return;
    }

    if (index == 0)
    {
        game->popState();
    }
    else if (index == 1)
    {
        game->returnToLobby();
    }
    else if (index == 2)
    {
        game->returnToMainMenu();
    }
}

void OptionsState::draw()
{
    pausedLevel.draw();
    window->setView(window->getDefaultView());
    window->draw(backdrop);
    window->draw(panel);

    const sf::Vector2f panelCenter = panel.getPosition();
    sf::RectangleShape goldLine({
        panel.getSize().x * 0.60f,
        std::max(2.f, panel.getSize().x * 0.003f)
    });
    goldLine.setOrigin({goldLine.getSize().x * 0.5f, goldLine.getSize().y * 0.5f});
    goldLine.setPosition({
        panelCenter.x,
        panelCenter.y - panel.getSize().y * 0.29f
    });
    goldLine.setFillColor(sf::Color(223, 177, 82));
    window->draw(goldLine);

    const float ornamentSize = std::max(5.f, panel.getSize().x * 0.012f);
    for (const float xDirection : {-1.f, 1.f})
    {
        for (const float yDirection : {-1.f, 1.f})
        {
            sf::RectangleShape ornament({ornamentSize, ornamentSize});
            ornament.setOrigin({ornamentSize * 0.5f, ornamentSize * 0.5f});
            ornament.setRotation(sf::degrees(45.f));
            ornament.setPosition({
                panelCenter.x + xDirection * panel.getSize().x * 0.46f,
                panelCenter.y + yDirection * panel.getSize().y * 0.46f
            });
            ornament.setFillColor(sf::Color(105, 208, 235));
            window->draw(ornament);
        }
    }

    const float titlePixelSize = std::min(
        panel.getSize().x * 0.018f,
        panel.getSize().y * 0.025f);
    const sf::Vector2f titlePosition{
        panelCenter.x,
        panelCenter.y - panel.getSize().y * 0.365f
    };
    drawPixelText(
        "PAUSA",
        {titlePosition.x + 2.f, titlePosition.y + 3.f},
        titlePixelSize,
        sf::Color(18, 19, 38));
    drawPixelText(
        "PAUSA",
        titlePosition,
        titlePixelSize,
        sf::Color(255, 222, 139));

    for (std::size_t index = 0; index < buttons.size(); ++index)
    {
        const bool selected = static_cast<int>(index) == selectedButton;
        buttons[index].setFillColor(
            selected
                ? sf::Color(52, 48, 91, 250)
                : sf::Color(29, 34, 57, 245));
        buttons[index].setOutlineColor(
            selected
                ? sf::Color(244, 202, 105)
                : sf::Color(112, 137, 172));
        window->draw(buttons[index]);

        sf::RectangleShape innerHighlight({
            buttons[index].getSize().x - buttons[index].getSize().y * 0.18f,
            std::max(1.f, buttons[index].getSize().y * 0.035f)
        });
        innerHighlight.setOrigin({
            innerHighlight.getSize().x * 0.5f,
            innerHighlight.getSize().y * 0.5f
        });
        innerHighlight.setPosition({
            buttons[index].getPosition().x,
            buttons[index].getPosition().y -
                buttons[index].getSize().y * 0.35f
        });
        innerHighlight.setFillColor(
            selected
                ? sf::Color(126, 116, 190, 180)
                : sf::Color(86, 102, 139, 125));
        window->draw(innerHighlight);

        const float maximumPixelSize =
            buttons[index].getSize().y * 0.052f;
        const float widthLimitedPixelSize =
            buttons[index].getSize().x * 0.82f /
            (static_cast<float>(buttonLabels[index].size()) * 6.f);
        drawPixelText(
            buttonLabels[index],
            buttons[index].getPosition(),
            std::min(maximumPixelSize, widthLimitedPixelSize),
            selected ? sf::Color(255, 239, 190) : sf::Color(208, 216, 229));
    }
}

void OptionsState::updateLayout()
{
    const sf::Vector2u windowSize = window->getSize();
    const float width = static_cast<float>(windowSize.x);
    const float height = static_cast<float>(windowSize.y);
    const float scale = std::max(
        0.35f,
        std::min(width / 1920.f, height / 1080.f));
    const sf::Vector2f center(width * 0.5f, height * 0.5f);
    const sf::Vector2f panelSize(
        std::min(780.f * scale, width * 0.92f),
        std::min(660.f * scale, height * 0.92f));
    const sf::Vector2f buttonSize(
        panelSize.x * 0.82f,
        std::min(76.f * scale, panelSize.y * 0.14f));

    backdrop.setSize({width, height});
    backdrop.setFillColor(sf::Color(7, 8, 24, 190));

    panel.setSize(panelSize);
    panel.setOrigin(panelSize * 0.5f);
    panel.setPosition(center);
    panel.setFillColor(sf::Color(21, 23, 48, 247));
    panel.setOutlineColor(sf::Color(219, 174, 85));
    panel.setOutlineThickness(std::max(2.f, 4.f * scale));

    for (std::size_t index = 0; index < buttons.size(); ++index)
    {
        buttons[index].setSize(buttonSize);
        buttons[index].setOrigin(buttonSize * 0.5f);
        buttons[index].setPosition({
            center.x,
            center.y + (-44.f + static_cast<float>(index) * 98.f) * scale
        });
        buttons[index].setOutlineThickness(std::max(1.5f, 2.5f * scale));
    }
}

void OptionsState::updateHover()
{
    const sf::Vector2i mousePosition = sf::Mouse::getPosition(*window);
    const int hoveredButton = getSelectedButton({
        static_cast<float>(mousePosition.x),
        static_cast<float>(mousePosition.y)
    });
    if (hoveredButton >= 0)
    {
        selectedButton = hoveredButton;
    }
}

int OptionsState::getSelectedButton(sf::Vector2f mousePosition) const
{
    for (std::size_t index = 0; index < buttons.size(); ++index)
    {
        if (buttons[index].getGlobalBounds().contains(mousePosition))
        {
            return static_cast<int>(index);
        }
    }

    return -1;
}

void OptionsState::drawPixelText(
    const std::string& text,
    const sf::Vector2f& center,
    float pixelSize,
    const sf::Color& color)
{
    if (text.empty())
    {
        return;
    }

    const float charAdvance = 6.f * pixelSize;
    const float totalWidth =
        static_cast<float>(text.size()) * charAdvance - pixelSize;
    const float startX = center.x - totalWidth * 0.5f;
    const float startY = center.y - 3.5f * pixelSize;
    sf::RectangleShape pixel({pixelSize, pixelSize});
    pixel.setFillColor(color);

    for (std::size_t index = 0; index < text.size(); ++index)
    {
        const std::uint8_t* glyph = getPauseGlyph(text[index]);
        for (int row = 0; row < 7; ++row)
        {
            for (int column = 0; column < 5; ++column)
            {
                if ((glyph[row] & (1 << (4 - column))) == 0)
                {
                    continue;
                }

                pixel.setPosition({
                    startX + static_cast<float>(index) * charAdvance +
                        static_cast<float>(column) * pixelSize,
                    startY + static_cast<float>(row) * pixelSize
                });
                window->draw(pixel);
            }
        }
    }
}
