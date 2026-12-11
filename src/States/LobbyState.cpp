#include "include/States/LobbyState.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/States/LevelSelectionMenu.hpp"
#include "include/States/ShopRoomState.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <memory>

namespace
{
// Si agregas un PNG de fondo para la sala aquí, se carga automáticamente
constexpr char CustomLobbyBackgroundPath[] = "assets/lobby/fondo_lobby.png";
constexpr float MapDoorRevealDuration = 1.2f;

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
        default: return SPACE;
    }
}
}

LobbyState::LobbyState(sf::RenderWindow* window, Game* game)
    : State(window, game)
{
    player.configureSpriteAnimations(
        GameConfig::Level2::PlayerWalkSpritePath,
        GameConfig::Level2::PlayerMaskedWalkSpritePath,
        GameConfig::Level2::PlayerAttackSpritePath,
        GameConfig::Level2::PlayerDeathSpritePath);
    player.setVisualScale(2.8f);
    if (game != nullptr)
    {
        game->applyAdminBenefits(player);
    }

    tryLoadCustomBackground();
    updateLayout(true);
}

void LobbyState::tryLoadCustomBackground()
{
    if (!std::filesystem::exists(CustomLobbyBackgroundPath))
    {
        return;
    }

    if (roomTexture.loadFromFile(CustomLobbyBackgroundPath))
    {
        roomTexture.setSmooth(false);
        roomSprite.emplace(roomTexture);
        hasCustomRoomSprite = true;
    }
}

void LobbyState::updateLayout(bool resetPlayerPosition)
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

    wallFloorY = h * 0.58f;
    walkableBounds = sf::FloatRect(
        {w * 0.06f, wallFloorY + 26.f},
        {w * 0.88f, h * 0.28f});

    const float doorW = std::clamp(w * 0.078f, 84.f, 124.f);
    const float doorH = std::clamp(h * 0.24f, 146.f, 212.f);

    doors.clear();
    doors.push_back({
        PortalKind::MapTerminal,
        LevelEra::None,
        {w * 0.11f, wallFloorY},
        {doorW * 0.82f, doorH * 0.72f},
        doorW,
        120.f,
        sf::Color(175, 130, 255),
        "MAPA ARBOL"
    });
    doors.push_back({
        PortalKind::Shop,
        LevelEra::None,
        {w * 0.26f, wallFloorY},
        {doorW * 0.96f, doorH * 0.92f},
        doorW * 1.05f,
        120.f,
        sf::Color(250, 195, 75),
        "TIENDA"
    });
    doors.push_back({
        PortalKind::Era,
        LevelEra::Past,
        {w * 0.42f, wallFloorY},
        {doorW, doorH},
        doorW * 1.05f,
        120.f,
        sf::Color(235, 175, 70),
        "PASADO"
    });
    doors.push_back({
        PortalKind::Era,
        LevelEra::Present,
        {w * 0.58f, wallFloorY},
        {doorW, doorH},
        doorW * 1.05f,
        120.f,
        sf::Color(80, 220, 125),
        "PRESENTE"
    });
    doors.push_back({
        PortalKind::Era,
        LevelEra::Future,
        {w * 0.74f, wallFloorY},
        {doorW, doorH},
        doorW * 1.05f,
        120.f,
        sf::Color(70, 200, 245),
        "FUTURO"
    });
    doors.push_back({
        PortalKind::FinalBoss,
        LevelEra::None,
        {w * 0.89f, wallFloorY},
        {doorW * 1.15f, doorH * 1.10f},
        doorW * 1.2f,
        125.f,
        sf::Color(230, 65, 105),
        "JEFE FINAL"
    });

    if (resetPlayerPosition)
    {
        player.setPosition({w * 0.50f, wallFloorY + h * 0.17f});
    }
    else
    {
        clampPlayerToRoom();
    }
}

void LobbyState::clampPlayerToRoom()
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
    player.setPosition(pos);
}

int LobbyState::findNearestDoor() const
{
    const sf::Vector2f playerPos = player.getPosition();
    int bestIndex = -1;
    float bestDx = 0.f;

    for (std::size_t i = 0; i < doors.size(); ++i)
    {
        if (!isDoorVisible(doors[i]))
        {
            continue;
        }

        const float dx = std::abs(playerPos.x - doors[i].basePosition.x);
        const float dy = playerPos.y - doors[i].basePosition.y;

        const bool inFront =
            dx <= doors[i].interactWidth * 0.65f &&
            dy >= 0.f &&
            dy <= doors[i].interactDepth;

        if (inFront && (bestIndex < 0 || dx < bestDx))
        {
            bestIndex = static_cast<int>(i);
            bestDx = dx;
        }
    }

    return bestIndex;
}

void LobbyState::setFeedback(const std::string& message, const sf::Color& color)
{
    feedbackMessage = message;
    feedbackColor = color;
    feedbackTimer = 2.6f;
}

bool LobbyState::isDoorVisible(const DoorZone& door) const
{
    if (door.kind == PortalKind::MapTerminal)
    {
        return game != nullptr && game->areAllLevelsUnlocked();
    }
    return true;
}

bool LobbyState::isDoorCompleted(const DoorZone& door) const
{
    if (game == nullptr)
    {
        return false;
    }

    const LevelTree& tree = game->getLevelTree();
    if (door.kind == PortalKind::Era)
    {
        return tree.is_era_completed(door.era);
    }
    if (door.kind == PortalKind::FinalBoss)
    {
        const auto* finalBoss =
            tree.get_node(LevelInfo::Type::FinalBoss, LevelEra::None);
        return finalBoss != nullptr && finalBoss->get_key().completed;
    }
    return false;
}

bool LobbyState::isDoorAvailable(const DoorZone& door) const
{
    if (game == nullptr)
    {
        return false;
    }
    
    const LevelTree& tree = game->getLevelTree();
    if (door.kind == PortalKind::MapTerminal)
    {
        return true;
    }
    if (door.kind == PortalKind::FinalBoss)
    {
        return game->canFightFinalBoss();
    }
    if (tree.is_era_completed(door.era))
    {
        return false;
    }
    if (door.kind == PortalKind::MapTerminal || door.kind == PortalKind::Shop)
    {
        return true;
    }
    return tree.get_next_level(door.era) != nullptr ||
           tree.can_fight_mini_boss(door.era);
}

std::string LobbyState::getDoorSubtitle(const DoorZone& door) const
{
    if (game == nullptr)
    {
        return "";
    }

    const LevelTree& tree = game->getLevelTree();
    if (door.kind == PortalKind::MapTerminal)
    {
        return "VER ARBOL";
    }

    if (door.kind == PortalKind::Shop)
    {
        return "MEJORAS";
    }

    if (door.kind == PortalKind::FinalBoss)
    {
        if (isDoorCompleted(door))
        {
            return "DERROTADO";
        }
        return game->canFightFinalBoss() ? "DISPONIBLE" : "BLOQUEADA";
    }

    if (tree.is_era_completed(door.era))
    {
        return "COMPLETADA";
    }
    if (const auto* nextLevel = tree.get_next_level(door.era))
    {
        const std::string label =
            "NIVEL " + std::to_string(nextLevel->get_key().number);
        return nextLevel->get_key().has_state() ? label : label + " PROX";
    }
    if (tree.can_fight_mini_boss(door.era))
    {
        const auto* boss = tree.get_mini_boss(door.era);
        return (boss != nullptr && boss->get_key().has_state())
            ? "MINIJEFE"
            : "MINIJEFE PROX";
    }

    return "BLOQUEADA";
}

void LobbyState::interactWithDoor(const DoorZone& door)
{
    if (game == nullptr || game->isTransitioning())
    {
        return;
    }

    const sf::Vector2f irisCenter{
        player.getPosition().x,
        player.getPosition().y - 64.f
    };

    if (door.kind == PortalKind::MapTerminal)
    {
        Game* g = game;
        sf::RenderWindow* win = window;
        game->startIrisTransition(
            irisCenter,
            [g, win]()
            {
                g->pushState(std::make_shared<LevelSelectionMenu>(win, g));
            },
            0.30f,
            0.30f);
        return;
    }
    
     if (door.kind == PortalKind::Shop)
    {
        Game* g = game;
        sf::RenderWindow* win = window;
        game->startIrisTransition(
            irisCenter,
            [g, win]()
            {
                g->pushState(std::make_shared<ShopRoomState>(win, g));
            },
            0.35f,
            0.35f);
        return;
    }

    const LevelTree& tree = game->getLevelTree();

    if (door.kind == PortalKind::FinalBoss)
    {
        if (isDoorCompleted(door))
        {
            setFeedback("JEFE FINAL YA DERROTADO!", sf::Color(90, 235, 130));
            return;
        }
        if (!game->canFightFinalBoss())
        {
            setFeedback("COMPLETA LAS 3 ERAS PRIMERO", sf::Color(240, 110, 95));
            return;
        }
        const auto* finalBoss =
            tree.get_node(LevelInfo::Type::FinalBoss, LevelEra::None);
        if (finalBoss == nullptr || !finalBoss->get_key().has_state())
        {
            setFeedback("JEFE FINAL EN DESARROLLO", sf::Color(245, 200, 85));
            return;
        }

        Game* g = game;
        game->startIrisTransition(irisCenter, [g]() { g->startFinalBoss(); });
        return;
    }

    if (tree.is_era_completed(door.era))
    {
        setFeedback("ESTA ERA YA ESTA COMPLETADA!", sf::Color(90, 235, 130));
        return;
    }

    if (tree.get_next_level(door.era) != nullptr ||
        tree.can_fight_mini_boss(door.era))
    {
        Game* g = game;
        sf::RenderWindow* win = window;
        const LevelEra era = door.era;
        game->startIrisTransition(
            irisCenter,
            [g, win, era]()
            {
                g->pushState(
                    std::make_shared<LevelSelectionMenu>(win, g, era));
            });
        return;
    }

    setFeedback("PUERTA CERRADA", sf::Color(235, 95, 95));
}

void LobbyState::update(float deltaTime)
{
    pulseTimer += deltaTime;
    feedbackTimer = std::max(0.f, feedbackTimer - deltaTime);
    mapDoorRevealTimer = std::max(0.f, mapDoorRevealTimer - deltaTime);

    player.update(deltaTime, true);
    clampPlayerToRoom();
    activeDoorIndex = findNearestDoor();
}

void LobbyState::handleEvent(sf::Event& event)
{
    if (event.is<sf::Event::Resized>())
    {
        updateLayout(false);
        return;
    }

    if (game != nullptr && game->processCheatEvent(event))
    {
        game->applyAdminBenefits(player);
        mapDoorRevealTimer = MapDoorRevealDuration;
        activeDoorIndex = findNearestDoor();
        setFeedback("PUERTA DEL ARBOL DESBLOQUEADA!", sf::Color(255, 215, 75));
        return;
    }

    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
    {
        if (keyPressed->code == sf::Keyboard::Key::Escape && game != nullptr)
        {
            game->returnToMainMenu();
            return;
        }

        if ((keyPressed->code == sf::Keyboard::Key::E ||
             keyPressed->code == sf::Keyboard::Key::Enter) &&
            activeDoorIndex >= 0 &&
            activeDoorIndex < static_cast<int>(doors.size()))
        {
            interactWithDoor(doors[static_cast<std::size_t>(activeDoorIndex)]);
            return;
        }
    }
}

void LobbyState::draw()
{
    window->setView(window->getDefaultView());
    drawRoom();

    for (std::size_t i = 0; i < doors.size(); ++i)
        {
            if (!isDoorVisible(doors[i]))
            {
                continue;
            }

            const bool isRevealingMapDoor =
                doors[i].kind == PortalKind::MapTerminal &&
                mapDoorRevealTimer > 0.f;
            const float revealProgress = isRevealingMapDoor
                ? 1.f - (mapDoorRevealTimer / MapDoorRevealDuration)
                : 1.f;

            if (!isRevealingMapDoor || revealProgress >= 0.30f)
            {
                drawDoor(doors[i], static_cast<int>(i) == activeDoorIndex);
            }

            if (isRevealingMapDoor)
            {
                drawMapDoorRevealEffect(doors[i]);
            }
        }

    player.draw(*window);
    drawHud();
}

void LobbyState::drawRoom()
{
    if (hasCustomRoomSprite && roomSprite.has_value())
    {
        window->draw(*roomSprite);
        return;
    }

    const sf::Vector2u size = window->getSize();
    const float w = static_cast<float>(size.x);
    const float h = static_cast<float>(size.y);

    // Pared del pasillo estilo salón clásico
    sf::RectangleShape wall({w, wallFloorY});
    wall.setFillColor(sf::Color(34, 30, 44));
    window->draw(wall);

    // Franja decorativa superior
    sf::RectangleShape upperTrim({w, 16.f});
    upperTrim.setPosition({0.f, h * 0.16f});
    upperTrim.setFillColor(sf::Color(58, 50, 74));
    window->draw(upperTrim);

    // Columnas entre puertas
    const float pillarPositions[] = {0.03f, 0.185f, 0.34f, 0.50f, 0.66f, 0.815f, 0.97f};
    for (float ratio : pillarPositions)
    {
        sf::RectangleShape pillar({24.f, wallFloorY - h * 0.16f});
        pillar.setOrigin({12.f, 0.f});
        pillar.setPosition({w * ratio, h * 0.16f});
        pillar.setFillColor(sf::Color(48, 44, 62));
        pillar.setOutlineThickness(2.f);
        pillar.setOutlineColor(sf::Color(24, 20, 32));
        window->draw(pillar);
    }

    // Zócalo en la unión pared-piso
    sf::RectangleShape baseboard({w, 14.f});
    baseboard.setPosition({0.f, wallFloorY - 14.f});
    baseboard.setFillColor(sf::Color(68, 58, 80));
    window->draw(baseboard);

    // Suelo del corredor con baldosas
    sf::RectangleShape floor({w, h - wallFloorY});
    floor.setPosition({0.f, wallFloorY});
    floor.setFillColor(sf::Color(24, 26, 36));
    window->draw(floor);

    // Alfombra roja/dorada a lo largo del pasillo (guiño al castillo de Mario 64)
    sf::RectangleShape carpet({w * 0.88f, h * 0.16f});
    carpet.setPosition({w * 0.06f, wallFloorY + h * 0.08f});
    carpet.setFillColor(sf::Color(115, 28, 42));
    carpet.setOutlineThickness(4.f);
    carpet.setOutlineColor(sf::Color(215, 175, 75));
    window->draw(carpet);

    // Líneas de baldosas en el suelo
    const sf::Color tileLine(38, 42, 58, 160);
    for (float x = 0.f; x < w; x += 80.f)
    {
        sf::RectangleShape line({1.f, h - wallFloorY});
        line.setPosition({x, wallFloorY});
        line.setFillColor(tileLine);
        window->draw(line);
    }
}

void LobbyState::drawDoor(const DoorZone& door, bool isHighlighted)
{
    const bool available = isDoorAvailable(door);
    const bool completed = isDoorCompleted(door);

    sf::Color accent = door.themeColor;
    if (completed)
    {
        accent = sf::Color(90, 230, 130);
    }
    else if (!available)
    {
        accent = sf::Color(115, 110, 130);
    }

    const float w = door.doorSize.x;
    const float h = door.doorSize.y;
    const float left = door.basePosition.x - w * 0.5f;
    const float top = door.basePosition.y - h;
    const float archRadius = w * 0.5f;

    // Tapete frente a la puerta (zona de entrada)
    sf::RectangleShape mat({w * 0.92f, 22.f});
    mat.setOrigin({w * 0.46f, 0.f});
    mat.setPosition({door.basePosition.x, door.basePosition.y + 6.f});
    mat.setFillColor(
        isHighlighted
            ? sf::Color(accent.r, accent.g, accent.b, 140)
            : sf::Color(42, 46, 62, 180));
    mat.setOutlineThickness(2.f);
    mat.setOutlineColor(isHighlighted ? sf::Color::White : accent);
    window->draw(mat);

    // Arco superior de piedra/marco
    sf::CircleShape frameArch(archRadius + 8.f);
    frameArch.setOrigin({archRadius + 8.f, archRadius + 8.f});
    frameArch.setPosition({door.basePosition.x, top + archRadius});
    frameArch.setFillColor(sf::Color(58, 52, 70));
    frameArch.setOutlineThickness(isHighlighted ? 4.f : 2.f);
    frameArch.setOutlineColor(isHighlighted ? sf::Color::White : accent);
    window->draw(frameArch);

    // Cuerpo del marco rectangular
    sf::RectangleShape frameBody({w + 16.f, h - archRadius});
    frameBody.setPosition({left - 8.f, top + archRadius});
    frameBody.setFillColor(sf::Color(58, 52, 70));
    frameBody.setOutlineThickness(isHighlighted ? 4.f : 2.f);
    frameBody.setOutlineColor(isHighlighted ? sf::Color::White : accent);
    window->draw(frameBody);

    // Hoja de madera o pantalla (si es terminal)
    const sf::Color leafColor =
        door.kind == PortalKind::MapTerminal
            ? sf::Color(28, 22, 48)
            : (available ? sf::Color(112, 68, 42) : sf::Color(56, 48, 54));

    sf::CircleShape innerArch(archRadius);
    innerArch.setOrigin({archRadius, archRadius});
    innerArch.setPosition({door.basePosition.x, top + archRadius});
    innerArch.setFillColor(leafColor);
    window->draw(innerArch);

    sf::RectangleShape innerBody({w, h - archRadius});
    innerBody.setPosition({left, top + archRadius});
    innerBody.setFillColor(leafColor);
    window->draw(innerBody);

    // División central de puerta doble y paneles decorativos
    if (door.kind != PortalKind::MapTerminal)
    {
        sf::RectangleShape seam({3.f, h - 10.f});
        seam.setOrigin({1.5f, 0.f});
        seam.setPosition({door.basePosition.x, top + 10.f});
        seam.setFillColor(sf::Color(35, 22, 16));
        window->draw(seam);

        // Pomos dorados estilo Mario 64
        const float knobY = door.basePosition.y - h * 0.42f;
        for (float sign : {-1.f, 1.f})
        {
            sf::CircleShape knob(5.f);
            knob.setOrigin({5.f, 5.f});
            knob.setPosition({door.basePosition.x + sign * 12.f, knobY});
            knob.setFillColor(available ? sf::Color(245, 205, 80) : sf::Color(110, 110, 120));
            window->draw(knob);
        }
    }

    // Emblema luminoso central (estrella/sello de la era)
    const float pulse = 1.f + 0.12f * std::sin(pulseTimer * 3.5f);
    const float emblemR = (door.kind == PortalKind::FinalBoss ? 22.f : 16.f) * pulse;
    sf::CircleShape emblem(emblemR);
    emblem.setOrigin({emblemR, emblemR});
    emblem.setPosition({door.basePosition.x, top + h * 0.34f});
    sf::Color emblemColor = accent;
    emblemColor.a = available || completed ? 220 : 90;
    emblem.setFillColor(emblemColor);
    emblem.setOutlineThickness(2.5f);
    emblem.setOutlineColor(sf::Color(255, 245, 200, available ? 220 : 80));
    window->draw(emblem);

    // Placa con el nombre sobre el arco
    sf::RectangleShape plaque({w + 26.f, 30.f});
    plaque.setOrigin({(w + 26.f) * 0.5f, 15.f});
    plaque.setPosition({door.basePosition.x, top - 24.f});
    plaque.setFillColor(sf::Color(18, 22, 32, 235));
    plaque.setOutlineThickness(2.f);
    plaque.setOutlineColor(isHighlighted ? sf::Color::White : accent);
    window->draw(plaque);

    drawPixelText(
        door.title,
        {door.basePosition.x, top - 24.f},
        2.0f,
        isHighlighted ? sf::Color::White : accent);

    drawPixelText(
        getDoorSubtitle(door),
        {door.basePosition.x, door.basePosition.y + 42.f},
        1.8f,
        available ? sf::Color(235, 240, 245) : sf::Color(150, 155, 170));
}

void LobbyState::drawMapDoorRevealEffect(const DoorZone& door)
{
    const float t = std::clamp(
        1.f - (mapDoorRevealTimer / MapDoorRevealDuration),
        0.f,
        1.f);
    const float flashIntensity = std::clamp(
        t < 0.32f ? (t / 0.32f) : (1.f - (t - 0.32f) / 0.68f),
        0.f,
        1.f);

    // 1. Haz de luz vertical violeta con nucleo dorado
    const float beamWidth =
        (door.doorSize.x * 1.45f) * (0.25f + 0.75f * flashIntensity);
    sf::RectangleShape outerBeam({beamWidth, door.basePosition.y});
    outerBeam.setOrigin({beamWidth * 0.5f, 0.f});
    outerBeam.setPosition({door.basePosition.x, 0.f});
    outerBeam.setFillColor(sf::Color(
        185,
        135,
        255,
        static_cast<std::uint8_t>(160.f * flashIntensity)));
    window->draw(outerBeam);

    const float coreWidth = beamWidth * 0.42f;
    sf::RectangleShape innerBeam({coreWidth, door.basePosition.y});
    innerBeam.setOrigin({coreWidth * 0.5f, 0.f});
    innerBeam.setPosition({door.basePosition.x, 0.f});
    innerBeam.setFillColor(sf::Color(
        255,
        240,
        180,
        static_cast<std::uint8_t>(215.f * flashIntensity)));
    window->draw(innerBeam);

    // 2. Destello frontal que cubre el instante en que aparece la puerta
    const float boxW = door.doorSize.x + 28.f;
    const float boxH = door.doorSize.y + 24.f;
    sf::RectangleShape flashBox({boxW, boxH});
    flashBox.setOrigin({boxW * 0.5f, boxH - 8.f});
    flashBox.setPosition({door.basePosition.x, door.basePosition.y + 4.f});
    flashBox.setFillColor(sf::Color(
        255,
        245,
        210,
        static_cast<std::uint8_t>(235.f * flashIntensity * flashIntensity)));
    window->draw(flashBox);

    // 3. Dos ondas expansivas centradas en la puerta
    const sf::Vector2f ringCenter{
        door.basePosition.x,
        door.basePosition.y - door.doorSize.y * 0.55f
    };

    const float r1 = 18.f + t * 145.f;
    sf::CircleShape ring1(r1);
    ring1.setOrigin({r1, r1});
    ring1.setPosition(ringCenter);
    ring1.setFillColor(sf::Color::Transparent);
    ring1.setOutlineThickness(3.5f);
    ring1.setOutlineColor(sf::Color(
        255,
        215,
        85,
        static_cast<std::uint8_t>(220.f * (1.f - t))));
    window->draw(ring1);

    const float t2 = std::clamp((t - 0.12f) / 0.88f, 0.f, 1.f);
    if (t2 > 0.f)
    {
        const float r2 = 12.f + t2 * 115.f;
        sf::CircleShape ring2(r2);
        ring2.setOrigin({r2, r2});
        ring2.setPosition(ringCenter);
        ring2.setFillColor(sf::Color::Transparent);
        ring2.setOutlineThickness(3.f);
        ring2.setOutlineColor(sf::Color(
            175,
            130,
            255,
            static_cast<std::uint8_t>(200.f * (1.f - t2))));
        window->draw(ring2);
    }

    // 4. Chispas pixeladas ascendentes alrededor del marco
    constexpr int SparkCount = 8;
    constexpr float TwoPi = 6.28318530718f;
    const std::uint8_t sparkAlpha =
        static_cast<std::uint8_t>(240.f * (1.f - t));

    for (int i = 0; i < SparkCount; ++i)
    {
        const float angle =
            (TwoPi / static_cast<float>(SparkCount)) * static_cast<float>(i) +
            t * 2.2f;
        const float spreadX =
            std::cos(angle) * (door.doorSize.x * (0.45f + 0.55f * t));
        const float liftY =
            door.doorSize.y * (0.20f + 0.85f * t) +
            std::sin(angle * 2.f) * 18.f;

        sf::RectangleShape spark({7.f, 7.f});
        spark.setOrigin({3.5f, 3.5f});
        spark.setPosition({
            door.basePosition.x + spreadX,
            door.basePosition.y - liftY
        });
        spark.setFillColor(
            (i % 2 == 0)
                ? sf::Color(255, 225, 110, sparkAlpha)
                : sf::Color(195, 150, 255, sparkAlpha));
        window->draw(spark);
    }
}

void LobbyState::drawHud()
{
    const sf::Vector2u size = window->getSize();
    const float w = static_cast<float>(size.x);
    const float h = static_cast<float>(size.y);

    drawPixelText(
        "CHRONO-CRAT // SALA DE PUERTAS",
        {w * 0.5f, h * 0.06f},
        3.4f,
        sf::Color(245, 210, 95));

    if (game != nullptr)
    {
        const std::string coinsText =
            "MONEDAS: " + std::to_string(game->getAccumulatedCoins());
        drawPixelTextLeft(
            coinsText,
            {w * 0.04f, h * 0.05f},
            2.3f,
            sf::Color(255, 215, 85));
    }

    if (activeDoorIndex >= 0 &&
        activeDoorIndex < static_cast<int>(doors.size()))
    {
        const DoorZone& active = doors[static_cast<std::size_t>(activeDoorIndex)];
        const std::string prompt =
            "[E] ENTRAR - " + active.title + " (" + getDoorSubtitle(active) + ")";

        sf::RectangleShape banner({620.f, 42.f});
        banner.setOrigin({310.f, 21.f});
        banner.setPosition({w * 0.5f, h * 0.125f});
        banner.setFillColor(sf::Color(16, 20, 30, 235));
        banner.setOutlineThickness(2.5f);
        banner.setOutlineColor(active.themeColor);
        window->draw(banner);

        drawPixelText(prompt, {w * 0.5f, h * 0.125f}, 2.0f, sf::Color::White);
    }

    if (feedbackTimer > 0.f && !feedbackMessage.empty())
    {
        drawPixelText(feedbackMessage, {w * 0.5f, h * 0.90f}, 2.4f, feedbackColor);
    }

    drawPixelText(
        "WASD MOVER  |  E ABRIR PUERTA  |  ESC MENU",
        {w * 0.5f, h * 0.955f},
        2.0f,
        sf::Color(175, 185, 205));
}

void LobbyState::drawPixelText(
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

void LobbyState::drawPixelTextLeft(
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