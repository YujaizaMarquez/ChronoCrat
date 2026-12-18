#include "include/States/ShopRoomState.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/States/UpgradeShopState.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <memory>

namespace
{
// Coloca aqui tus sprites cuando los tengas listos
constexpr char CustomShopBackgroundPath[] = "assets/lobby/fondo_tienda.png";
constexpr char CustomVendorSpritePath[] = "assets/lobby/vendedor.png";

// Si tu sprite del vendedor es un spritesheet horizontal (ej. 4 frames), cambia este valor
constexpr int VendorFrameCount = 1;
constexpr float VendorFrameDuration = 0.22f;
constexpr float VendorTargetHeight = 165.f;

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
    static constexpr std::uint8_t LBRACK[7] = {0x0E, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0E};
    static constexpr std::uint8_t RBRACK[7] = {0x0E, 0x02, 0x02, 0x02, 0x02, 0x02, 0x0E};
    static constexpr std::uint8_t PIPE[7] = {0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
    static constexpr std::uint8_t EXCL[7] = {0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04};
    static constexpr std::uint8_t DOT[7] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C};
    static constexpr std::uint8_t QUEST[7] = {0x0E, 0x11, 0x01, 0x06, 0x04, 0x00, 0x04};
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
        case '[': return LBRACK;
        case ']': return RBRACK;
        case '|': return PIPE;
        case '!': return EXCL;
        case '.': return DOT;
        case '?': return QUEST;
        default: return SPACE;
    }
}
}

ShopRoomState::ShopRoomState(sf::RenderWindow* window, Game* game)
    : State(window, game)
{
    if (game != nullptr)
    {
        game->getAudioManager().playMusic("tienda");
    }

    player.configureSpriteAnimations(
        GameConfig::Level2::PlayerWalkSpritePath,
        GameConfig::Level2::PlayerMaskedWalkSpritePath,
        GameConfig::Level2::PlayerAttackSpritePath,
        GameConfig::Level2::PlayerDeathSpritePath);
    player.setVisualScale(2.8f);

    tryLoadCustomAssets();
    updateLayout(true);
}

void ShopRoomState::tryLoadCustomAssets()
{
    if (std::filesystem::exists(CustomShopBackgroundPath) &&
        roomTexture.loadFromFile(CustomShopBackgroundPath))
    {
        roomTexture.setSmooth(false);
        roomSprite.emplace(roomTexture);
        hasCustomRoomSprite = true;
    }

    if (std::filesystem::exists(CustomVendorSpritePath) &&
        vendorTexture.loadFromFile(CustomVendorSpritePath))
    {
        vendorTexture.setSmooth(false);
        vendorSprite.emplace(vendorTexture);
        hasCustomVendorSprite = true;

        const sf::Vector2u texSize = vendorTexture.getSize();
        const int frameWidth = static_cast<int>(texSize.x) / std::max(1, VendorFrameCount);
        const int frameHeight = static_cast<int>(texSize.y);
        vendorSprite->setTextureRect(sf::IntRect({0, 0}, {frameWidth, frameHeight}));
        vendorSprite->setOrigin({
            static_cast<float>(frameWidth) * 0.5f,
            static_cast<float>(frameHeight)
        });
        const float scale = VendorTargetHeight / std::max(1.f, static_cast<float>(frameHeight));
        vendorSprite->setScale({scale, scale});
    }
}

void ShopRoomState::updateLayout(bool resetPlayerPosition)
{
    const sf::Vector2u size = window->getSize();
    const float w = static_cast<float>(size.x);
    const float h = static_cast<float>(size.y);

    if (hasCustomRoomSprite && roomSprite.has_value())
    {
        const sf::Vector2u texSize = roomTexture.getSize();
        roomSprite->setScale({
            w / static_cast<float>(texSize.x),
            h / static_cast<float>(texSize.y)
        });
    }

    wallFloorY = h * 0.60f;
    walkableBounds = sf::FloatRect(
        {w * 0.12f, wallFloorY + 34.f},
        {w * 0.76f, h * 0.25f});

    exitDoorSize = {
        std::clamp(w * 0.085f, 92.f, 130.f),
        std::clamp(h * 0.24f, 148.f, 210.f)
    };
    exitDoorBase = {w * 0.20f, wallFloorY};

    vendorPosition = {w * 0.68f, wallFloorY + 12.f};
    const float counterW = std::clamp(w * 0.24f, 240.f, 360.f);
    const float counterH = 66.f;
    counterBounds = sf::FloatRect(
        {vendorPosition.x - counterW * 0.5f, wallFloorY - 26.f},
        {counterW, counterH});

    if (hasCustomVendorSprite && vendorSprite.has_value())
    {
        vendorSprite->setPosition({vendorPosition.x, wallFloorY + 18.f});
    }

    if (resetPlayerPosition)
    {
        player.setPosition({exitDoorBase.x + 24.f, wallFloorY + h * 0.14f});
    }
    else
    {
        clampPlayerToRoom();
    }
}

void ShopRoomState::clampPlayerToRoom()
{
    sf::Vector2f pos = player.getPosition();
    pos.x = std::clamp(
        pos.x,
        walkableBounds.position.x,
        walkableBounds.position.x + walkableBounds.size.x);
    pos.y = std::clamp(
        pos.y,
        walkableBounds.position.y,
        walkableBounds.position.y + walkableBounds.size.y);

    // Evita que el jugador atraviese el mostrador del vendedor
    const float counterLeft = counterBounds.position.x - 16.f;
    const float counterRight = counterBounds.position.x + counterBounds.size.x + 16.f;
    const float counterFrontY = counterBounds.position.y + counterBounds.size.y + 18.f;
    if (pos.x >= counterLeft && pos.x <= counterRight && pos.y < counterFrontY)
    {
        pos.y = counterFrontY;
    }

    player.setPosition(pos);
}

ShopRoomState::InteractionTarget ShopRoomState::findInteractionTarget() const
{
    const sf::Vector2f pos = player.getPosition();

    const float vendorDx = std::abs(pos.x - vendorPosition.x);
    const float vendorDy = pos.y - (counterBounds.position.y + counterBounds.size.y);
    if (vendorDx <= counterBounds.size.x * 0.62f && vendorDy >= 0.f && vendorDy <= 125.f)
    {
        return InteractionTarget::Vendor;
    }

    const float doorDx = std::abs(pos.x - exitDoorBase.x);
    const float doorDy = pos.y - exitDoorBase.y;
    if (doorDx <= exitDoorSize.x * 0.85f && doorDy >= 0.f && doorDy <= 130.f)
    {
        return InteractionTarget::ExitDoor;
    }

    return InteractionTarget::None;
}

void ShopRoomState::openUpgradeShop()
{
    if (game == nullptr || game->isTransitioning())
    {
        return;
    }

    game->pushState(std::make_shared<UpgradeShopState>(
        window,
        game,
        *this,
        game->getShopSystem(),
        nullptr));
}

void ShopRoomState::exitToLobby()
{
    if (game == nullptr || game->isTransitioning())
    {
        return;
    }

    const sf::Vector2f irisCenter{
        player.getPosition().x,
        player.getPosition().y - 64.f
    };
    Game* g = game;
    game->startIrisTransition(
        irisCenter,
        [g]()
        {
            g->popState();
            g->getAudioManager().playMusic("lobby");
        },
        0.35f,
        0.35f);
}

void ShopRoomState::update(float deltaTime)
{
    pulseTimer += deltaTime;

    if (hasCustomVendorSprite && vendorSprite.has_value() && VendorFrameCount > 1)
    {
        vendorAnimTimer += deltaTime;
        if (vendorAnimTimer >= VendorFrameDuration)
        {
            vendorAnimTimer -= VendorFrameDuration;
            vendorFrame = (vendorFrame + 1) % VendorFrameCount;
            const sf::Vector2u texSize = vendorTexture.getSize();
            const int frameWidth = static_cast<int>(texSize.x) / VendorFrameCount;
            const int frameHeight = static_cast<int>(texSize.y);
            vendorSprite->setTextureRect(
                sf::IntRect({vendorFrame * frameWidth, 0}, {frameWidth, frameHeight}));
        }
    }

    player.update(deltaTime, true);
    clampPlayerToRoom();
    activeTarget = findInteractionTarget();
}

void ShopRoomState::handleEvent(sf::Event& event)
{
    if (event.is<sf::Event::Resized>())
    {
        updateLayout(false);
        return;
    }

    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
    {
        if (keyPressed->code == sf::Keyboard::Key::Escape)
        {
            exitToLobby();
            return;
        }

        if (keyPressed->code == sf::Keyboard::Key::E ||
            keyPressed->code == sf::Keyboard::Key::Enter)
        {
            if (activeTarget == InteractionTarget::Vendor)
            {
                openUpgradeShop();
            }
            else if (activeTarget == InteractionTarget::ExitDoor)
            {
                exitToLobby();
            }
            return;
        }
    }
}

void ShopRoomState::draw()
{
    window->setView(window->getDefaultView());
    drawRoom();
    drawExitDoor(activeTarget == InteractionTarget::ExitDoor);
    drawVendorAndCounter(activeTarget == InteractionTarget::Vendor);
    player.draw(*window);
    drawHud();
}

void ShopRoomState::drawRoom()
{
    if (hasCustomRoomSprite && roomSprite.has_value())
    {
        window->draw(*roomSprite);
        return;
    }

    const sf::Vector2u size = window->getSize();
    const float w = static_cast<float>(size.x);
    const float h = static_cast<float>(size.y);

    // Pared de madera calida de tienda
    sf::RectangleShape wall({w, wallFloorY});
    wall.setFillColor(sf::Color(44, 32, 28));
    window->draw(wall);

    // Vigas verticales de madera
    const float beamRatios[] = {0.08f, 0.35f, 0.52f, 0.88f};
    for (float ratio : beamRatios)
    {
        sf::RectangleShape beam({26.f, wallFloorY});
        beam.setOrigin({13.f, 0.f});
        beam.setPosition({w * ratio, 0.f});
        beam.setFillColor(sf::Color(62, 42, 30));
        beam.setOutlineThickness(2.f);
        beam.setOutlineColor(sf::Color(28, 18, 14));
        window->draw(beam);
    }

    // Estanterias decorativas detras del vendedor
    for (int shelf = 0; shelf < 2; ++shelf)
    {
        const float shelfY = wallFloorY - 195.f + static_cast<float>(shelf) * 62.f;
        sf::RectangleShape plank({w * 0.28f, 12.f});
        plank.setOrigin({w * 0.14f, 0.f});
        plank.setPosition({vendorPosition.x, shelfY});
        plank.setFillColor(sf::Color(92, 58, 34));
        plank.setOutlineThickness(2.f);
        plank.setOutlineColor(sf::Color(42, 24, 14));
        window->draw(plank);

        const sf::Color bottleColors[] = {
            sf::Color(90, 215, 140),
            sf::Color(240, 175, 65),
            sf::Color(90, 185, 245),
            sf::Color(225, 95, 110)
        };
        for (int b = 0; b < 4; ++b)
        {
            const float bx = vendorPosition.x - w * 0.10f + static_cast<float>(b) * (w * 0.065f);
            sf::RectangleShape bottle({16.f, 24.f});
            bottle.setOrigin({8.f, 24.f});
            bottle.setPosition({bx, shelfY});
            bottle.setFillColor(bottleColors[(b + shelf) % 4]);
            bottle.setOutlineThickness(1.5f);
            bottle.setOutlineColor(sf::Color(22, 18, 22));
            window->draw(bottle);
        }
    }

    // Luz calida colgante sobre el mostrador
    const float glowRadius = 110.f + 8.f * std::sin(pulseTimer * 2.5f);
    sf::CircleShape lanternGlow(glowRadius);
    lanternGlow.setOrigin({glowRadius, glowRadius});
    lanternGlow.setPosition({vendorPosition.x, wallFloorY - 235.f});
    lanternGlow.setFillColor(sf::Color(255, 200, 95, 32));
    window->draw(lanternGlow);

    sf::RectangleShape chain({3.f, wallFloorY - 245.f});
    chain.setOrigin({1.5f, 0.f});
    chain.setPosition({vendorPosition.x, 0.f});
    chain.setFillColor(sf::Color(110, 95, 78));
    window->draw(chain);

    sf::RectangleShape lantern({22.f, 28.f});
    lantern.setOrigin({11.f, 14.f});
    lantern.setPosition({vendorPosition.x, wallFloorY - 235.f});
    lantern.setFillColor(sf::Color(255, 215, 110));
    lantern.setOutlineThickness(2.5f);
    lantern.setOutlineColor(sf::Color(70, 48, 28));
    window->draw(lantern);

    // Zocalo y piso de tablones
    sf::RectangleShape baseboard({w, 14.f});
    baseboard.setPosition({0.f, wallFloorY - 14.f});
    baseboard.setFillColor(sf::Color(78, 52, 36));
    window->draw(baseboard);

    sf::RectangleShape floor({w, h - wallFloorY});
    floor.setPosition({0.f, wallFloorY});
    floor.setFillColor(sf::Color(34, 26, 24));
    window->draw(floor);

    for (float y = wallFloorY + 34.f; y < h; y += 42.f)
    {
        sf::RectangleShape plankLine({w, 1.5f});
        plankLine.setPosition({0.f, y});
        plankLine.setFillColor(sf::Color(52, 38, 32, 160));
        window->draw(plankLine);
    }

    // Alfombra acogedora frente al mostrador
    sf::RectangleShape rug({counterBounds.size.x + 80.f, h * 0.14f});
    rug.setOrigin({rug.getSize().x * 0.5f, 0.f});
    rug.setPosition({vendorPosition.x, wallFloorY + 62.f});
    rug.setFillColor(sf::Color(110, 42, 48));
    rug.setOutlineThickness(3.f);
    rug.setOutlineColor(sf::Color(225, 180, 75));
    window->draw(rug);
}

void ShopRoomState::drawExitDoor(bool isHighlighted)
{
    const sf::Color accent(130, 195, 245);
    const float w = exitDoorSize.x;
    const float h = exitDoorSize.y;
    const float left = exitDoorBase.x - w * 0.5f;
    const float top = exitDoorBase.y - h;
    const float archRadius = w * 0.5f;

    sf::RectangleShape mat({w * 0.92f, 22.f});
    mat.setOrigin({w * 0.46f, 0.f});
    mat.setPosition({exitDoorBase.x, exitDoorBase.y + 6.f});
    mat.setFillColor(
        isHighlighted
            ? sf::Color(accent.r, accent.g, accent.b, 145)
            : sf::Color(46, 40, 44, 190));
    mat.setOutlineThickness(2.f);
    mat.setOutlineColor(isHighlighted ? sf::Color::White : accent);
    window->draw(mat);

    sf::CircleShape frameArch(archRadius + 8.f);
    frameArch.setOrigin({archRadius + 8.f, archRadius + 8.f});
    frameArch.setPosition({exitDoorBase.x, top + archRadius});
    frameArch.setFillColor(sf::Color(70, 52, 40));
    frameArch.setOutlineThickness(isHighlighted ? 4.f : 2.f);
    frameArch.setOutlineColor(isHighlighted ? sf::Color::White : accent);
    window->draw(frameArch);

    sf::RectangleShape frameBody({w + 16.f, h - archRadius});
    frameBody.setPosition({left - 8.f, top + archRadius});
    frameBody.setFillColor(sf::Color(70, 52, 40));
    frameBody.setOutlineThickness(isHighlighted ? 4.f : 2.f);
    frameBody.setOutlineColor(isHighlighted ? sf::Color::White : accent);
    window->draw(frameBody);

    sf::CircleShape innerArch(archRadius);
    innerArch.setOrigin({archRadius, archRadius});
    innerArch.setPosition({exitDoorBase.x, top + archRadius});
    innerArch.setFillColor(sf::Color(92, 58, 36));
    window->draw(innerArch);

    sf::RectangleShape innerBody({w, h - archRadius});
    innerBody.setPosition({left, top + archRadius});
    innerBody.setFillColor(sf::Color(92, 58, 36));
    window->draw(innerBody);

    sf::RectangleShape plaque({w + 26.f, 28.f});
    plaque.setOrigin({(w + 26.f) * 0.5f, 14.f});
    plaque.setPosition({exitDoorBase.x, top - 22.f});
    plaque.setFillColor(sf::Color(20, 22, 30, 235));
    plaque.setOutlineThickness(2.f);
    plaque.setOutlineColor(isHighlighted ? sf::Color::White : accent);
    window->draw(plaque);

    drawPixelText(
        "SALIR",
        {exitDoorBase.x, top - 22.f},
        2.0f,
        isHighlighted ? sf::Color::White : accent);
}

void ShopRoomState::drawVendorAndCounter(bool isHighlighted)
{
    const sf::Color accent(245, 200, 80);

    // Personaje vendedor detras del mostrador
    if (hasCustomVendorSprite && vendorSprite.has_value())
    {
        window->draw(*vendorSprite);
    }
    else
    {
        // Silueta temporal del vendedor hasta colocar assets/lobby/vendedor.png
        const float bob = std::sin(pulseTimer * 2.8f) * 3.f;
        sf::RectangleShape cloak({68.f, 96.f});
        cloak.setOrigin({34.f, 96.f});
        cloak.setPosition({vendorPosition.x, wallFloorY + 6.f + bob});
        cloak.setFillColor(sf::Color(72, 54, 96));
        cloak.setOutlineThickness(2.5f);
        cloak.setOutlineColor(sf::Color(235, 190, 75));
        window->draw(cloak);

        sf::CircleShape hood(28.f);
        hood.setOrigin({28.f, 28.f});
        hood.setPosition({vendorPosition.x, wallFloorY - 96.f + bob});
        hood.setFillColor(sf::Color(54, 40, 76));
        hood.setOutlineThickness(2.5f);
        hood.setOutlineColor(sf::Color(235, 190, 75));
        window->draw(hood);

        for (float sign : {-9.f, 9.f})
        {
            sf::CircleShape eye(3.5f);
            eye.setOrigin({3.5f, 3.5f});
            eye.setPosition({vendorPosition.x + sign, wallFloorY - 96.f + bob});
            eye.setFillColor(sf::Color(255, 235, 145));
            window->draw(eye);
        }
    }

    // Mostrador de madera delante del vendedor
    sf::RectangleShape counterBody(counterBounds.size);
    counterBody.setPosition(counterBounds.position);
    counterBody.setFillColor(sf::Color(102, 64, 36));
    counterBody.setOutlineThickness(isHighlighted ? 3.5f : 2.f);
    counterBody.setOutlineColor(isHighlighted ? sf::Color::White : accent);
    window->draw(counterBody);

    sf::RectangleShape counterTop({counterBounds.size.x + 14.f, 14.f});
    counterTop.setPosition({
        counterBounds.position.x - 7.f,
        counterBounds.position.y - 6.f
    });
    counterTop.setFillColor(sf::Color(142, 92, 50));
    counterTop.setOutlineThickness(2.f);
    counterTop.setOutlineColor(sf::Color(58, 34, 18));
    window->draw(counterTop);

    // Globo de dialogo cuando te acercas al mostrador
    if (isHighlighted)
    {
        sf::RectangleShape bubble({350.f, 38.f});
        bubble.setOrigin({175.f, 19.f});
        bubble.setPosition({vendorPosition.x, wallFloorY - 175.f});
        bubble.setFillColor(sf::Color(20, 22, 30, 240));
        bubble.setOutlineThickness(2.f);
        bubble.setOutlineColor(accent);
        window->draw(bubble);

        drawPixelText(
            "QUE MEJORAS BUSCAS?",
            {vendorPosition.x, wallFloorY - 175.f},
            1.9f,
            sf::Color(255, 235, 170));
    }
}

void ShopRoomState::drawHud()
{
    const sf::Vector2u size = window->getSize();
    const float w = static_cast<float>(size.x);
    const float h = static_cast<float>(size.y);

    drawPixelText(
        "TIENDA DE MEJORAS",
        {w * 0.5f, h * 0.06f},
        3.4f,
        sf::Color(245, 210, 95));

    if (game != nullptr)
    {
        drawPixelTextLeft(
            "MONEDAS: " + std::to_string(
                game->getShopSystem().getAccumulatedCoins()),
            {w * 0.04f, h * 0.05f},
            2.3f,
            sf::Color(255, 215, 85));
    }

    if (activeTarget != InteractionTarget::None)
    {
        const std::string prompt = activeTarget == InteractionTarget::Vendor
            ? "[E] COMERCIAR CON EL VENDEDOR"
            : "[E] VOLVER AL LOBBY";
        const sf::Color borderColor = activeTarget == InteractionTarget::Vendor
            ? sf::Color(245, 200, 80)
            : sf::Color(130, 195, 245);

        sf::RectangleShape banner({540.f, 42.f});
        banner.setOrigin({270.f, 21.f});
        banner.setPosition({w * 0.5f, h * 0.125f});
        banner.setFillColor(sf::Color(16, 20, 30, 235));
        banner.setOutlineThickness(2.5f);
        banner.setOutlineColor(borderColor);
        window->draw(banner);

        drawPixelText(prompt, {w * 0.5f, h * 0.125f}, 2.0f, sf::Color::White);
    }

    drawPixelText(
        "WASD MOVER  |  E INTERACTUAR  |  ESC VOLVER AL LOBBY",
        {w * 0.5f, h * 0.955f},
        2.0f,
        sf::Color(185, 190, 205));
}

void ShopRoomState::drawPixelText(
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

    drawPixelTextLeft(
        text,
        {center.x - totalWidth * 0.5f, center.y - totalHeight * 0.5f},
        pixelSize,
        color);
}

void ShopRoomState::drawPixelTextLeft(
    const std::string& text,
    const sf::Vector2f& topLeft,
    float pixelSize,
    const sf::Color& color)
{
    if (text.empty())
    {
        return;
    }

    const float charAdvance = 6.f * pixelSize;
    sf::RectangleShape pixel({pixelSize, pixelSize});
    pixel.setFillColor(color);

    for (std::size_t i = 0; i < text.size(); ++i)
    {
        const std::uint8_t* glyph = getGlyph5x7(text[i]);
        const float charX = topLeft.x + static_cast<float>(i) * charAdvance;

        for (int row = 0; row < 7; ++row)
        {
            for (int col = 0; col < 5; ++col)
            {
                if ((glyph[row] & (1 << (4 - col))) != 0)
                {
                    pixel.setPosition({
                        charX + static_cast<float>(col) * pixelSize,
                        topLeft.y + static_cast<float>(row) * pixelSize
                    });
                    window->draw(pixel);
                }
            }
        }
    }
}