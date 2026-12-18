#include "include/States/SettingsState.hpp"
#include "include/Game.hpp"
#include "include/States/SaveSlotState.hpp"
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <memory>
#include <unordered_map>

namespace
{
const std::unordered_map<char, std::array<std::uint8_t, 7>>& getPixelGlyphs()
{
    static const std::unordered_map<char, std::array<std::uint8_t, 7>> glyphs{
        {'A', {14, 17, 17, 31, 17, 17, 17}},
        {'B', {30, 17, 17, 30, 17, 17, 30}},
        {'C', {14, 17, 16, 16, 16, 17, 14}},
        {'D', {30, 17, 17, 17, 17, 17, 30}},
        {'E', {31, 16, 16, 30, 16, 16, 31}},
        {'F', {31, 16, 16, 30, 16, 16, 16}},
        {'G', {14, 17, 16, 23, 17, 17, 15}},
        {'H', {17, 17, 17, 31, 17, 17, 17}},
        {'I', {14, 4, 4, 4, 4, 4, 14}},
        {'J', {7, 2, 2, 2, 18, 18, 12}},
        {'K', {17, 18, 20, 24, 20, 18, 17}},
        {'L', {16, 16, 16, 16, 16, 16, 31}},
        {'M', {17, 27, 21, 21, 17, 17, 17}},
        {'N', {17, 25, 21, 19, 17, 17, 17}},
        {'O', {14, 17, 17, 17, 17, 17, 14}},
        {'P', {30, 17, 17, 30, 16, 16, 16}},
        {'Q', {14, 17, 17, 17, 21, 18, 13}},
        {'R', {30, 17, 17, 30, 20, 18, 17}},
        {'S', {15, 16, 16, 14, 1, 1, 30}},
        {'T', {31, 4, 4, 4, 4, 4, 4}},
        {'U', {17, 17, 17, 17, 17, 17, 14}},
        {'V', {17, 17, 17, 17, 17, 10, 4}},
        {'W', {17, 17, 17, 21, 21, 21, 10}},
        {'X', {17, 17, 10, 4, 10, 17, 17}},
        {'Y', {17, 17, 10, 4, 4, 4, 4}},
        {'Z', {31, 1, 2, 4, 8, 16, 31}},
        {'0', {14, 17, 19, 21, 25, 17, 14}},
        {'1', {4, 12, 4, 4, 4, 4, 14}},
        {'2', {14, 17, 1, 2, 4, 8, 31}},
        {'3', {30, 1, 1, 14, 1, 1, 30}},
        {'4', {2, 6, 10, 18, 31, 2, 2}},
        {'5', {31, 16, 16, 30, 1, 1, 30}},
        {'6', {14, 16, 16, 30, 17, 17, 14}},
        {'7', {31, 1, 2, 4, 8, 8, 8}},
        {'8', {14, 17, 17, 14, 17, 17, 14}},
        {'9', {14, 17, 17, 15, 1, 1, 14}},
        {'%', {17, 2, 4, 8, 17, 0, 0}},
        {' ', {0, 0, 0, 0, 0, 0, 0}}
    };
    return glyphs;
}
}

SettingsState::SettingsState(
    sf::RenderWindow* window,
    Game* game,
    State& backgroundState)
    : State(window, game),
      backgroundState(backgroundState)
{
    if (game != nullptr)
    {
        volumeLevels = {
            game->getAudioManager().getEffectVolume(),
            game->getAudioManager().getMusicVolume()
        };
    }
    updateLayout();
}

void SettingsState::update(float)
{
    updateHover();
}

void SettingsState::handleEvent(sf::Event& event)
{
    if (event.is<sf::Event::Resized>())
    {
        updateLayout();
        return;
    }

    if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>())
    {
        if (draggingVolume >= 0)
        {
            updateVolumeFromPointer(
                draggingVolume,
                static_cast<float>(mouseMoved->position.x));
        }
        return;
    }

    if (const auto* mouseReleased =
            event.getIf<sf::Event::MouseButtonReleased>())
    {
        if (mouseReleased->button == sf::Mouse::Button::Left)
        {
            draggingVolume = -1;
        }
        return;
    }

    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
    {
        if (keyPressed->code == sf::Keyboard::Key::Escape ||
            keyPressed->code == sf::Keyboard::Key::Backspace)
        {
            if (game != nullptr)
            {
                game->popState();
            }
            return;
        }
        if (keyPressed->code == sf::Keyboard::Key::Up ||
            keyPressed->code == sf::Keyboard::Key::W)
        {
            selectedButton =
                (selectedButton + static_cast<int>(actionButtons.size()) - 1) %
                static_cast<int>(actionButtons.size());
            return;
        }
        if (keyPressed->code == sf::Keyboard::Key::Down ||
            keyPressed->code == sf::Keyboard::Key::S)
        {
            selectedButton =
                (selectedButton + 1) % static_cast<int>(actionButtons.size());
            return;
        }
        if (keyPressed->code == sf::Keyboard::Key::Enter ||
            keyPressed->code == sf::Keyboard::Key::Space)
        {
            activateButton(selectedButton);
            return;
        }
    }

    const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
    if (mouseEvent == nullptr ||
        mouseEvent->button != sf::Mouse::Button::Left)
    {
        return;
    }

    const sf::Vector2f pointerPosition{
        static_cast<float>(mouseEvent->position.x),
        static_cast<float>(mouseEvent->position.y)
    };
    const int volume = getHoveredVolume(pointerPosition);
    if (volume >= 0)
    {
        if (game != nullptr)
        {
            game->getAudioManager().playEffect("jump");
        }
        draggingVolume = volume;
        updateVolumeFromPointer(volume, pointerPosition.x);
        return;
    }

    const int button = getHoveredButton(pointerPosition);
    if (button >= 0)
    {
        if (game != nullptr)
        {
            game->getAudioManager().playEffect("jump");
        }
        activateButton(button);
    }
}

void SettingsState::activateButton(int index)
{
    if (game == nullptr)
    {
        return;
    }

    if (index == 0)
    {
        game->pushState(std::make_shared<SaveSlotState>(
            window,
            game,
            *this,
            SaveSlotState::Mode::Delete));
    }
    else if (index == 1)
    {
        window->close();
    }
    else if (index == 2)
    {
        game->popState();
    }
}

void SettingsState::draw()
{
    backgroundState.draw();
    window->setView(window->getDefaultView());
    window->draw(backdrop);
    window->draw(panel);

    const sf::Vector2f center = panel.getPosition();
    sf::RectangleShape accentLine({
        panel.getSize().x * 0.62f,
        std::max(2.f, panel.getSize().x * 0.003f)
    });
    accentLine.setOrigin({
        accentLine.getSize().x * 0.5f,
        accentLine.getSize().y * 0.5f
    });
    accentLine.setPosition({
        center.x,
        center.y - panel.getSize().y * 0.34f
    });
    accentLine.setFillColor(sf::Color(223, 177, 82));
    window->draw(accentLine);

    const float titlePixelSize = std::min(
        panel.getSize().x * 0.010f,
        panel.getSize().y * 0.018f);
    drawPixelText(
        "CONFIGURACION",
        {center.x + 2.f, center.y - panel.getSize().y * 0.415f + 3.f},
        titlePixelSize,
        sf::Color(18, 19, 38));
    drawPixelText(
        "CONFIGURACION",
        {center.x, center.y - panel.getSize().y * 0.415f},
        titlePixelSize,
        sf::Color(255, 222, 139));

    const std::array<std::string, 2> volumeLabels{"EFECTOS", "MUSICA"};
    for (std::size_t index = 0; index < volumeTracks.size(); ++index)
    {
        const sf::Vector2f trackPosition = volumeTracks[index].getPosition();
        const sf::Vector2f trackSize = volumeTracks[index].getSize();
        drawPixelText(
            volumeLabels[index],
            {trackPosition.x - trackSize.x * 0.5f -
                 92.f * (trackSize.x / 360.f) -
                 20.f * (trackSize.x / 360.f),
             trackPosition.y + trackSize.y * 0.5f},
            std::max(2.f, trackSize.y * 0.22f),
            sf::Color(221, 226, 238));
        window->draw(volumeTracks[index]);
        window->draw(volumeFills[index]);
        drawPixelText(
            std::to_string(
                static_cast<int>(volumeLevels[index] + 0.5f)) + "%",
            {trackPosition.x + trackSize.x * 0.5f +
                 55.f * (trackSize.x / 360.f),
             trackPosition.y + trackSize.y * 0.5f},
            std::max(2.f, trackSize.y * 0.22f),
            sf::Color(255, 222, 139));
    }
    const std::array<std::string, 3> labels{
        "BORRAR PARTIDAS",
        "SALIR DEL JUEGO",
        "VOLVER"
    };
    for (std::size_t index = 0; index < actionButtons.size(); ++index)
    {
        const bool selected = static_cast<int>(index) == selectedButton;
        actionButtons[index].setFillColor(
            selected
                ? sf::Color(52, 48, 91, 250)
                : sf::Color(29, 34, 57, 245));
        actionButtons[index].setOutlineColor(
            selected
                ? sf::Color(244, 202, 105)
                : sf::Color(112, 137, 172));
        window->draw(actionButtons[index]);
        const float pixelSize = std::min(
            actionButtons[index].getSize().y * 0.052f,
            actionButtons[index].getSize().x * 0.82f /
                (static_cast<float>(labels[index].size()) * 6.f));
        drawPixelText(
            labels[index],
            actionButtons[index].getPosition(),
            pixelSize,
            selected ? sf::Color(255, 239, 190) : sf::Color(208, 216, 229));
    }
}

void SettingsState::updateLayout()
{
    const sf::Vector2u windowSize = window->getSize();
    const float width = static_cast<float>(windowSize.x);
    const float height = static_cast<float>(windowSize.y);
    const float scale = std::max(
        0.35f,
        std::min(width / 1920.f, height / 1080.f));
    const sf::Vector2f center(width * 0.5f, height * 0.5f);
    const sf::Vector2f panelSize(
        std::min(900.f * scale, width * 0.94f),
        std::min(800.f * scale, height * 0.94f));
    const sf::Vector2f buttonSize(
        panelSize.x * 0.72f,
        std::min(66.f * scale, panelSize.y * 0.11f));

    backdrop.setSize({width, height});
    backdrop.setFillColor(sf::Color(7, 8, 24, 190));

    panel.setSize(panelSize);
    panel.setOrigin(panelSize * 0.5f);
    panel.setPosition(center);
    panel.setFillColor(sf::Color(21, 23, 48, 247));
    panel.setOutlineColor(sf::Color(219, 174, 85));
    panel.setOutlineThickness(std::max(2.f, 4.f * scale));

    const sf::Vector2f trackSize(panelSize.x * 0.38f, 20.f * scale);
    for (std::size_t index = 0; index < volumeTracks.size(); ++index)
    {
        const float rowY =
            center.y - panelSize.y * 0.20f +
            static_cast<float>(index) * 92.f * scale;
        volumeTracks[index].setSize(trackSize);
        volumeTracks[index].setOrigin(trackSize * 0.5f);
        volumeTracks[index].setPosition({center.x + 36.f * scale, rowY});
        volumeTracks[index].setFillColor(sf::Color(13, 17, 33));
        volumeTracks[index].setOutlineColor(sf::Color(112, 137, 172));
        volumeTracks[index].setOutlineThickness(std::max(1.f, 2.f * scale));

        updateVolumeFill(static_cast<int>(index));
        volumeFills[index].setFillColor(sf::Color(105, 208, 235, 190));
    }

    const float actionStartY = std::max(
        center.y + panelSize.y * 0.10f,
        volumeTracks[1].getPosition().y + 48.f + 24.f * scale +
            buttonSize.y * 0.5f);
    for (std::size_t index = 0; index < actionButtons.size(); ++index)
    {
        actionButtons[index].setSize(buttonSize);
        actionButtons[index].setOrigin(buttonSize * 0.5f);
        actionButtons[index].setPosition({
            center.x,
            actionStartY +
                static_cast<float>(index) * (buttonSize.y + 16.f * scale)
        });
        actionButtons[index].setOutlineThickness(std::max(1.5f, 2.5f * scale));
    }
}

void SettingsState::updateHover()
{
    const sf::Vector2i mousePosition = sf::Mouse::getPosition(*window);
    const int hoveredButton = getHoveredButton({
        static_cast<float>(mousePosition.x),
        static_cast<float>(mousePosition.y)
    });
    if (hoveredButton >= 0)
    {
        selectedButton = hoveredButton;
    }
}

int SettingsState::getHoveredButton(const sf::Vector2f& position) const
{
    for (std::size_t index = 0; index < actionButtons.size(); ++index)
    {
        if (actionButtons[index].getGlobalBounds().contains(position))
        {
            return static_cast<int>(index);
        }
    }
    return -1;
}

int SettingsState::getHoveredVolume(const sf::Vector2f& position) const
{
    for (std::size_t index = 0; index < volumeTracks.size(); ++index)
    {
        if (volumeTracks[index].getGlobalBounds().contains(position))
        {
            return static_cast<int>(index);
        }
    }
    return -1;
}

void SettingsState::updateVolumeFromPointer(int index, float pointerX)
{
    if (game == nullptr ||
        index < 0 ||
        index >= static_cast<int>(volumeTracks.size()))
    {
        return;
    }

    const sf::Vector2f trackPosition =
        volumeTracks[static_cast<std::size_t>(index)].getPosition();
    const float trackWidth =
        volumeTracks[static_cast<std::size_t>(index)].getSize().x;
    if (trackWidth <= 0.f)
    {
        return;
    }

    const float trackLeft = trackPosition.x - trackWidth * 0.5f;
    const float normalized = std::clamp(
        (pointerX - trackLeft) / trackWidth,
        0.f,
        1.f);
    const float volume = std::round(normalized * 100.f);
    volumeLevels[static_cast<std::size_t>(index)] = volume;

    if (index == 0)
    {
        game->getAudioManager().setEffectVolume(volume);
    }
    else
    {
        game->getAudioManager().setMusicVolume(volume);
    }
    updateVolumeFill(index);
}

void SettingsState::updateVolumeFill(int index)
{
    const std::size_t volumeIndex = static_cast<std::size_t>(index);
    const sf::Vector2f trackSize = volumeTracks[volumeIndex].getSize();
    const sf::Vector2f trackPosition =
        volumeTracks[volumeIndex].getPosition();
    const float padding = trackSize.y * 0.2f;
    const float fillWidth = std::max(
        0.f,
        trackSize.x - padding * 2.f) *
        volumeLevels[volumeIndex] / 100.f;
    const sf::Vector2f fillSize{
        fillWidth,
        trackSize.y * 0.45f
    };
    volumeFills[volumeIndex].setSize(fillSize);
    volumeFills[volumeIndex].setOrigin({0.f, fillSize.y * 0.5f});
    volumeFills[volumeIndex].setPosition({
        trackPosition.x - trackSize.x * 0.5f + padding,
        trackPosition.y
    });
}

void SettingsState::drawPixelText(
    const std::string& text,
    const sf::Vector2f& center,
    float pixelSize,
    const sf::Color& color)
{
    if (text.empty())
    {
        return;
    }

    const float advance = 6.f * pixelSize;
    const float totalWidth = static_cast<float>(text.size()) * advance - pixelSize;
    const float startX = center.x - totalWidth * 0.5f;
    const float startY = center.y - 3.5f * pixelSize;
    sf::RectangleShape pixel({pixelSize, pixelSize});
    pixel.setFillColor(color);

    for (std::size_t index = 0; index < text.size(); ++index)
    {
        const char character = static_cast<char>(
            std::toupper(static_cast<unsigned char>(text[index])));
        const auto glyph = getPixelGlyphs().find(character);
        if (glyph == getPixelGlyphs().end())
        {
            continue;
        }
        for (int row = 0; row < 7; ++row)
        {
            for (int column = 0; column < 5; ++column)
            {
                if ((glyph->second[row] & (1 << (4 - column))) == 0)
                {
                    continue;
                }
                pixel.setPosition({
                    startX + static_cast<float>(index) * advance +
                        static_cast<float>(column) * pixelSize,
                    startY + static_cast<float>(row) * pixelSize
                });
                window->draw(pixel);
            }
        }
    }
}
