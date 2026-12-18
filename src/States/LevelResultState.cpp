#include "include/States/LevelResultState.hpp"
#include "include/Game.hpp"
#include "include/States/SaveSlotState.hpp"
#include <cctype>
#include <cstdint>
#include <memory>

namespace
{
const std::uint8_t* getGlyph5x7(char rawChar)
{
    const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(rawChar)));
    static constexpr std::uint8_t A[7] = {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t B[7] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t C[7] = {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E};
    static constexpr std::uint8_t D[7] = {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t E[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t F[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
    static constexpr std::uint8_t G[7] = {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t H[7] = {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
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

    switch (c)
    {
        case 'A': return A;
        case 'B': return B;
        case 'C': return C;
        case 'D': return D;
        case 'E': return E;
        case 'F': return F;
        case 'G': return G;
        case 'H': return H;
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

LevelResultState::LevelResultState(
    sf::RenderWindow* window,
    Game* game,
    State& backgroundLevel,
    Result result,
    bool nextIsFinalBoss)
    : State(window, game),
      backgroundLevel(backgroundLevel),
      result(result),
      nextIsFinalBoss(nextIsFinalBoss)
{
    if (result == Result::Victory)
    {
        buttonLabels[0] = nextIsFinalBoss ? "NIVEL FINAL" : "SIGUIENTE NIVEL";
        buttonLabels[1] = "VOLVER AL LOBBY";
        buttonLabels[2] = "GUARDAR PARTIDA";
    }
    else
    {
        buttonLabels[0] = "REINTENTAR";
        buttonLabels[1] = "VOLVER AL LOBBY";
        buttonLabels[2] = "MENU PRINCIPAL";
    }

    updateLayout();
}

void LevelResultState::updateLayout()
{
    const sf::Vector2u windowSize = window->getSize();
    const float centerX = static_cast<float>(windowSize.x) * 0.5f;
    const float centerY = static_cast<float>(windowSize.y) * 0.5f;

    const sf::Vector2f buttonSize(390.f, 64.f);
    const float firstButtonY = centerY - 24.f;
    const float spacing = 84.f;

    for (std::size_t i = 0; i < buttons.size(); ++i)
    {
        buttons[i].setSize(buttonSize);
        buttons[i].setOrigin({buttonSize.x * 0.5f, buttonSize.y * 0.5f});
        buttons[i].setPosition({
            centerX,
            firstButtonY + static_cast<float>(i) * spacing
        });
        buttons[i].setOutlineThickness(3.f);
    }
}

int LevelResultState::getHoveredButton(const sf::Vector2f& mousePosition) const
{
    for (std::size_t i = 0; i < buttons.size(); ++i)
    {
        if (buttons[i].getGlobalBounds().contains(mousePosition))
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void LevelResultState::activateButton(int index)
{
    if (game == nullptr)
    {
        return;
    }

    if (index == 0)
{
    if (result == Result::Victory)
    {
        if (nextIsFinalBoss)
        {
            game->launchFinalBossFromVictory();
        }
        else
        {
            game->startNextLevel();
        }
    }
    else
    {
        game->retryCurrentLevel();
    }
    return;
}

    if (index == 1)
    {
        game->returnToLobby();
        return;
    }

    if (index == 2)
    {
        if (result == Result::Victory)
        {
            game->pushState(std::make_shared<SaveSlotState>(
                window,
                game,
                *this,
                SaveSlotState::Mode::Save));
        }
        else
        {
            game->returnToMainMenu();
        }
    }
}

void LevelResultState::update(float)
{
    const sf::Vector2i mousePos = sf::Mouse::getPosition(*window);
    const int hovered = getHoveredButton({
        static_cast<float>(mousePos.x),
        static_cast<float>(mousePos.y)
    });
    if (hovered >= 0)
    {
        selectedIndex = hovered;
    }
}

void LevelResultState::handleEvent(sf::Event& event)
{
    if (event.is<sf::Event::Resized>())
    {
        updateLayout();
        return;
    }

    const int count = static_cast<int>(buttons.size());
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
    {
        if (keyPressed->code == sf::Keyboard::Key::Up ||
            keyPressed->code == sf::Keyboard::Key::W)
        {
            selectedIndex = (selectedIndex + count - 1) % count;
            return;
        }
        if (keyPressed->code == sf::Keyboard::Key::Down ||
            keyPressed->code == sf::Keyboard::Key::S)
        {
            selectedIndex = (selectedIndex + 1) % count;
            return;
        }
        if (keyPressed->code == sf::Keyboard::Key::Enter ||
            keyPressed->code == sf::Keyboard::Key::Space)
        {
            activateButton(selectedIndex);
            return;
        }
        if (keyPressed->code == sf::Keyboard::Key::Escape)
        {
            game->returnToLobby();
            return;
        }
    }

    if (const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (mouseEvent->button == sf::Mouse::Button::Left)
        {
            const int clicked = getHoveredButton({
                static_cast<float>(mouseEvent->position.x),
                static_cast<float>(mouseEvent->position.y)
            });
            if (clicked >= 0)
            {
                activateButton(clicked);
            }
        }
    }
}

void LevelResultState::draw()
{
    backgroundLevel.draw();

    window->setView(window->getDefaultView());
    const sf::Vector2u windowSize = window->getSize();
    const float centerX = static_cast<float>(windowSize.x) * 0.5f;
    const float centerY = static_cast<float>(windowSize.y) * 0.5f;

    sf::RectangleShape overlay({
        static_cast<float>(windowSize.x),
        static_cast<float>(windowSize.y)
    });
    const std::uint8_t overlayAlpha =
        (result == Result::Victory && nextIsFinalBoss) ? 120 : 175;
    overlay.setFillColor(sf::Color(10, 12, 18, overlayAlpha));
    window->draw(overlay);

    const sf::Color accentColor = result == Result::Victory
        ? (nextIsFinalBoss
               ? sf::Color(230, 248, 255)
               : sf::Color(70, 210, 115))
        : sf::Color(220, 65, 65);

    sf::RectangleShape panel({540.f, 440.f});
    panel.setOrigin({270.f, 220.f});
    panel.setPosition({centerX, centerY + 18.f});
    panel.setFillColor(sf::Color(22, 26, 36, 235));
    panel.setOutlineColor(accentColor);
    panel.setOutlineThickness(4.f);
    window->draw(panel);

    const std::string title = result == Result::Victory ? "VICTORIA" : "DERROTA";
    drawPixelText(title, {centerX, centerY - 135.f}, 8.f, accentColor);

    for (std::size_t i = 0; i < buttons.size(); ++i)
    {
        const bool isSelected = static_cast<int>(i) == selectedIndex;
        buttons[i].setFillColor(
            isSelected
                ? sf::Color(48, 56, 74, 245)
                : sf::Color(32, 36, 48, 230));
        buttons[i].setOutlineColor(
            isSelected
                ? accentColor
                : sf::Color(110, 118, 135));
        window->draw(buttons[i]);

        drawPixelText(
            buttonLabels[i],
            buttons[i].getPosition(),
            3.3f,
            isSelected ? sf::Color::White : sf::Color(200, 205, 215));
    }
}

void LevelResultState::drawPixelText(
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
    const float totalHeight = 7.f * pixelSize;
    const float startX = center.x - totalWidth * 0.5f;
    const float startY = center.y - totalHeight * 0.5f;

    sf::RectangleShape pixel({pixelSize, pixelSize});
    pixel.setFillColor(color);

    for (std::size_t i = 0; i < text.size(); ++i)
    {
        const std::uint8_t* glyph = getGlyph5x7(text[i]);
        const float charX = startX + static_cast<float>(i) * charAdvance;

        for (int row = 0; row < 7; ++row)
        {
            for (int col = 0; col < 5; ++col)
            {
                if ((glyph[row] & (1 << (4 - col))) != 0)
                {
                    pixel.setPosition({
                        charX + static_cast<float>(col) * pixelSize,
                        startY + static_cast<float>(row) * pixelSize
                    });
                    window->draw(pixel);
                }
            }
        }
    }
}