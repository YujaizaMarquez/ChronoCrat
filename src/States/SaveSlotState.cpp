#include "include/States/SaveSlotState.hpp"
#include "include/Game.hpp"
#include <cctype>
#include <cstdint>

namespace
{
const std::uint8_t* getGlyph5x7(char rawChar)
{
    const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(rawChar)));
    static constexpr std::uint8_t D0[7] = {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E};
    static constexpr std::uint8_t D1[7] = {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t D2[7] = {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F};
    static constexpr std::uint8_t D3[7] = {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E};
    static constexpr std::uint8_t D4[7] = {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02};
    static constexpr std::uint8_t D5[7] = {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E};
    static constexpr std::uint8_t D6[7] = {0x0E, 0x10, 0x1E, 0x11, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t D7[7] = {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08};
    static constexpr std::uint8_t D8[7] = {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t D9[7] = {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x0E};
    static constexpr std::uint8_t A[7] = {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t B[7] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t C[7] = {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E};
    static constexpr std::uint8_t D[7] = {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t E[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t F[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
    static constexpr std::uint8_t G[7] = {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t H[7] = {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t I[7] = {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t J[7] = {0x07, 0x02, 0x02, 0x02, 0x12, 0x12, 0x0C};
    static constexpr std::uint8_t K[7] = {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11};
    static constexpr std::uint8_t L[7] = {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t M[7] = {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t N[7] = {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t O[7] = {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t P[7] = {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10};
    static constexpr std::uint8_t Q[7] = {0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D};
    static constexpr std::uint8_t R[7] = {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11};
    static constexpr std::uint8_t S[7] = {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E};
    static constexpr std::uint8_t T[7] = {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
    static constexpr std::uint8_t U[7] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t V[7] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04};
    static constexpr std::uint8_t W[7] = {0x11, 0x11, 0x11, 0x15, 0x15, 0x1B, 0x11};
    static constexpr std::uint8_t X[7] = {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11};
    static constexpr std::uint8_t Y[7] = {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04};
    static constexpr std::uint8_t Z[7] = {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F};
    static constexpr std::uint8_t MINUS[7] = {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00};
    static constexpr std::uint8_t COLON[7] = {0x00, 0x04, 0x00, 0x00, 0x00, 0x04, 0x00};
    static constexpr std::uint8_t SLASH[7] = {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10};
    static constexpr std::uint8_t PIPE[7] = {0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
    static constexpr std::uint8_t SPACE[7] = {0, 0, 0, 0, 0, 0, 0};

    switch (c)
    {
        case '0': return D0;
        case '1': return D1;
        case '2': return D2;
        case '3': return D3;
        case '4': return D4;
        case '5': return D5;
        case '6': return D6;
        case '7': return D7;
        case '8': return D8;
        case '9': return D9;
        case 'A': return A;
        case 'B': return B;
        case 'C': return C;
        case 'D': return D;
        case 'E': return E;
        case 'F': return F;
        case 'G': return G;
        case 'H': return H;
        case 'I': return I;
        case 'J': return J;
        case 'K': return K;
        case 'L': return L;
        case 'M': return M;
        case 'N': return N;
        case 'O': return O;
        case 'P': return P;
        case 'Q': return Q;
        case 'R': return R;
        case 'S': return S;
        case 'T': return T;
        case 'U': return U;
        case 'V': return V;
        case 'W': return W;
        case 'X': return X;
        case 'Y': return Y;
        case 'Z': return Z;
        case '-': return MINUS;
        case ':': return COLON;
        case '/': return SLASH;
        case '|': return PIPE;
        default: return SPACE;
    }
}
}

SaveSlotState::SaveSlotState(
    sf::RenderWindow* window,
    Game* game,
    State& backgroundState,
    Mode mode)
    : State(window, game),
      backgroundState(backgroundState),
      mode(mode)
{
    refreshSlotPreviews();
    updateLayout();
}

void SaveSlotState::refreshSlotPreviews()
{
    for (int slot = 1; slot <= SaveManager::SlotCount; ++slot)
    {
        SlotPreview& preview = previews[static_cast<std::size_t>(slot - 1)];
        SaveData data;
        if (SaveManager::hasSlot(slot))
        {
            preview.occupied = true;
            if (SaveManager::loadSlot(slot, data))
            {
                preview.title =
                    "RANURA " + std::to_string(slot) + " - " + data.savedAt;
                preview.subtitle = mode == Mode::Delete
                    ? "SELECCIONA PARA ELIMINAR"
                    : "NIVELES: " +
                          std::to_string(data.completedNodes.size()) +
                          " | MONEDAS: " +
                          std::to_string(data.accumulatedCoins);
            }
            else
            {
                preview.title =
                    "RANURA " + std::to_string(slot) + " - DATOS INVALIDOS";
                preview.subtitle = mode == Mode::Delete
                    ? "SELECCIONA PARA ELIMINAR"
                    : "ARCHIVO DANADO";
            }
        }
        else
        {
            preview.occupied = false;
            preview.title = "RANURA " + std::to_string(slot) + " - VACIA";
            preview.subtitle = mode == Mode::Save
                ? "PULSA PARA GUARDAR AQUI"
                : "SIN DATOS GUARDADOS";
        }
    }
}

void SaveSlotState::updateLayout()
{
    const sf::Vector2u windowSize = window->getSize();
    const float centerX = static_cast<float>(windowSize.x) * 0.5f;
    const float centerY = static_cast<float>(windowSize.y) * 0.5f;

    const sf::Vector2f slotSize(520.f, 84.f);
    const float firstSlotY = centerY - 82.f;
    const float spacing = 102.f;

    for (int i = 0; i < SaveManager::SlotCount; ++i)
    {
        sf::RectangleShape& btn = buttons[static_cast<std::size_t>(i)];
        btn.setSize(slotSize);
        btn.setOrigin({slotSize.x * 0.5f, slotSize.y * 0.5f});
        btn.setPosition({centerX, firstSlotY + static_cast<float>(i) * spacing});
        btn.setOutlineThickness(3.f);
    }

    sf::RectangleShape& backBtn = buttons[SaveManager::SlotCount];
    backBtn.setSize({280.f, 56.f});
    backBtn.setOrigin({140.f, 28.f});
    backBtn.setPosition({centerX, firstSlotY + static_cast<float>(SaveManager::SlotCount) * spacing + 14.f});
    backBtn.setOutlineThickness(3.f);
}

int SaveSlotState::getHoveredButton(const sf::Vector2f& mousePosition) const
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

void SaveSlotState::activateButton(int index)
{
    if (game == nullptr)
    {
        return;
    }

    if (index == SaveManager::SlotCount)
    {
        game->requestPopState();
        return;
    }

    if (index < 0 || index >= SaveManager::SlotCount)
    {
        return;
    }

    const int slot = index + 1;
    if (mode == Mode::Save)
    {
        if (game->saveGameToSlot(slot))
        {
            refreshSlotPreviews();
            feedbackMessage = "PARTIDA GUARDADA EN RANURA " + std::to_string(slot);
            feedbackColor = sf::Color(100, 230, 140);
        }
        else
        {
            feedbackMessage = "ERROR AL GUARDAR EN RANURA " + std::to_string(slot);
            feedbackColor = sf::Color(235, 100, 95);
        }
        return;
    }

    if (!previews[static_cast<std::size_t>(index)].occupied)
    {
        feedbackMessage = "RANURA " + std::to_string(slot) + " VACIA";
        feedbackColor = sf::Color(235, 110, 95);
        return;
    }

    if (mode == Mode::Delete)
    {
        if (pendingDeleteSlot != slot)
        {
            pendingDeleteSlot = slot;
            feedbackMessage =
                "PULSA DE NUEVO PARA BORRAR RANURA " + std::to_string(slot);
            feedbackColor = sf::Color(255, 190, 100);
            return;
        }

        pendingDeleteSlot = -1;
        if (SaveManager::deleteSlot(slot))
        {
            refreshSlotPreviews();
            feedbackMessage = "PARTIDA ELIMINADA";
            feedbackColor = sf::Color(100, 230, 140);
        }
        else
        {
            refreshSlotPreviews();
            feedbackMessage = "ERROR AL ELIMINAR LA PARTIDA";
            feedbackColor = sf::Color(235, 100, 95);
        }
        return;
    }

    if (!game->loadGameFromSlot(slot))
    {
        feedbackMessage = "NO SE PUDO CARGAR LA RANURA " + std::to_string(slot);
        feedbackColor = sf::Color(235, 100, 95);
    }
}

void SaveSlotState::update(float)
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

void SaveSlotState::handleEvent(sf::Event& event)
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
            if (mode == Mode::Delete && pendingDeleteSlot >= 0)
            {
                pendingDeleteSlot = -1;
                feedbackMessage = "ELIMINACION CANCELADA";
                feedbackColor = sf::Color(190, 200, 215);
                return;
            }
            activateButton(SaveManager::SlotCount);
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

void SaveSlotState::draw()
{
    backgroundState.draw();

    window->setView(window->getDefaultView());
    const sf::Vector2u windowSize = window->getSize();
    const float centerX = static_cast<float>(windowSize.x) * 0.5f;
    const float centerY = static_cast<float>(windowSize.y) * 0.5f;

    sf::RectangleShape overlay({
        static_cast<float>(windowSize.x),
        static_cast<float>(windowSize.y)
    });
    overlay.setFillColor(sf::Color(8, 10, 16, 195));
    window->draw(overlay);

    const sf::Color accent = mode == Mode::Save
        ? sf::Color(85, 215, 130)
        : (mode == Mode::Delete
               ? sf::Color(235, 105, 95)
               : sf::Color(90, 190, 245));

    sf::RectangleShape panel({640.f, 540.f});
    panel.setOrigin({320.f, 270.f});
    panel.setPosition({centerX, centerY + 12.f});
    panel.setFillColor(sf::Color(20, 24, 34, 245));
    panel.setOutlineColor(accent);
    panel.setOutlineThickness(4.f);
    window->draw(panel);

    const std::string header = mode == Mode::Save
        ? "GUARDAR PARTIDA"
        : (mode == Mode::Delete ? "ELIMINAR PARTIDA" : "CARGAR PARTIDA");
    drawPixelText(header, {centerX, centerY - 205.f}, 5.5f, accent);

    drawPixelText(
        "ELIGE UNA DE LAS 3 RANURAS",
        {centerX, centerY - 155.f},
        2.2f,
        sf::Color(195, 205, 220));

    for (int i = 0; i < SaveManager::SlotCount; ++i)
    {
        const bool isSelected = i == selectedIndex;
        const SlotPreview& preview = previews[static_cast<std::size_t>(i)];
        sf::RectangleShape& btn = buttons[static_cast<std::size_t>(i)];

        btn.setFillColor(
            isSelected
                ? sf::Color(48, 56, 76, 245)
                : sf::Color(30, 35, 48, 235));
        btn.setOutlineColor(
            isSelected
                ? accent
                : (preview.occupied ? sf::Color(135, 145, 165) : sf::Color(80, 88, 105)));
        window->draw(btn);

        const sf::Vector2f pos = btn.getPosition();
        drawPixelText(
            preview.title,
            {pos.x, pos.y - 14.f},
            2.4f,
            isSelected ? sf::Color::White : sf::Color(220, 225, 235));
        drawPixelText(
            preview.subtitle,
            {pos.x, pos.y + 18.f},
            1.8f,
            preview.occupied ? sf::Color(245, 210, 100) : sf::Color(150, 158, 172));
    }

    const bool backSelected = selectedIndex == SaveManager::SlotCount;
    sf::RectangleShape& backBtn = buttons[SaveManager::SlotCount];
    backBtn.setFillColor(
        backSelected ? sf::Color(55, 62, 82, 245) : sf::Color(34, 38, 50, 235));
    backBtn.setOutlineColor(
        backSelected ? accent : sf::Color(110, 118, 135));
    window->draw(backBtn);

    drawPixelText(
        "VOLVER",
        backBtn.getPosition(),
        2.8f,
        backSelected ? sf::Color::White : sf::Color(200, 205, 215));

    if (!feedbackMessage.empty())
    {
        drawPixelText(
            feedbackMessage,
            {centerX, centerY + 258.f},
            2.1f,
            feedbackColor);
    }
}

void SaveSlotState::drawPixelText(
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