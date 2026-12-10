#include "Game.hpp"
#include "GameConfig.hpp"
#include "States/LevelSelectionMenu.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <string>

namespace
{
const sf::Color UnavailableNodeColor(255, 105, 180);
const sf::Color AvailableNodeColor(255, 220, 75);
const sf::Color CompletedNodeColor(95, 220, 145);

std::size_t getLevelNodeCount(const Game* game, LevelEra era)
{
    const int levelCount = game == nullptr
        ? 2
        : game->getLevelTree().get_levels_per_era(era);
    return static_cast<std::size_t>(levelCount + 1);
}

void drawNodeGlow(sf::RenderWindow& window, const sf::CircleShape& node)
{
    const sf::Vector2f scale = node.getScale();
    const sf::Color color = node.getFillColor();
    const float glowScales[] = {1.7f, 1.4f, 1.15f};
    const std::uint8_t glowAlphas[] = {24, 38, 58};

    for (std::size_t i = 0; i < 3; ++i)
    {
        sf::CircleShape glow = node;
        sf::Color glowColor = color;
        glowColor.a = glowAlphas[i];
        glow.setFillColor(glowColor);
        glow.setOutlineColor(sf::Color::Transparent);
        glow.setScale({
            scale.x * glowScales[i],
            scale.y * glowScales[i]
        });
        window.draw(glow);
    }
}

const std::uint8_t* getTreeGlyph(char rawChar)
{
    const char c = static_cast<char>(
        std::toupper(static_cast<unsigned char>(rawChar)));
    static constexpr std::uint8_t A[7] = {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t B[7] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t D[7] = {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t E[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t F[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
    static constexpr std::uint8_t I[7] = {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t J[7] = {0x07, 0x02, 0x02, 0x02, 0x12, 0x12, 0x0C};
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
    static constexpr std::uint8_t ONE[7] = {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t TWO[7] = {0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F};
    static constexpr std::uint8_t THREE[7] = {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E};
    static constexpr std::uint8_t SPACE[7] = {0, 0, 0, 0, 0, 0, 0};
    static constexpr std::uint8_t HYPHEN[7] = {0, 0, 0, 0x1F, 0, 0, 0};

    switch (c)
    {
        case '1': return ONE;
        case '2': return TWO;
        case '3': return THREE;
        case '-': return HYPHEN;
        case 'A': return A;
        case 'B': return B;
        case 'D': return D;
        case 'E': return E;
        case 'F': return F;
        case 'I': return I;
        case 'J': return J;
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

LevelSelectionMenu::LevelSelectionMenu(
    sf::RenderWindow* window,
    Game* game,
    std::optional<LevelEra> focusedEra)
    : State(window, game),
      focusedEra(focusedEra),
      backgroundSprite(backgroundTexture)
{
    if (!backgroundTexture.loadFromFile(GameConfig::LevelMap::BackgroundPath))
    {
        throw std::runtime_error(
            std::string("No se pudo cargar ") + GameConfig::LevelMap::BackgroundPath);
    }

    const sf::Vector2u textureSize = backgroundTexture.getSize();
    if (textureSize.x !=
        GameConfig::LevelMap::FrameWidth * GameConfig::LevelMap::FrameCount)
    {
        throw std::runtime_error(
            "El ancho del spritesheet del mapa debe ser exactamente " +
            std::to_string(
                GameConfig::LevelMap::FrameWidth *
                GameConfig::LevelMap::FrameCount) +
            " pixeles");
    }

    backgroundTexture.setSmooth(false);
    backgroundSprite.setTextureRect(
        sf::IntRect(
            {0, 0},
            {GameConfig::LevelMap::FrameWidth, static_cast<int>(textureSize.y)}));
    updateBackgroundScale();
    initializeTree();
    updateNodeColors();
}

void LevelSelectionMenu::updateBackgroundScale()
{
    const sf::Vector2u textureSize = backgroundTexture.getSize();
    const sf::Vector2u windowSize = window->getSize();

    backgroundSprite.setScale({
        static_cast<float>(windowSize.x) / GameConfig::LevelMap::FrameWidth,
        static_cast<float>(windowSize.y) / textureSize.y
    });
}

void LevelSelectionMenu::initializeTree()
{
    const sf::Vector2u size = window->getSize();
    const float width = static_cast<float>(size.x);
    const float height = static_cast<float>(size.y);
    const LevelEra eraValues[] = {
        LevelEra::Past,
        LevelEra::Present,
        LevelEra::Future
    };
    const bool zoomed = focusedEra.has_value();
    const float columnPositions[] = {
        width * 0.18f,
        width * 0.50f,
        width * 0.82f
    };
    const float fullLevelY[] = {
        height * 0.20f,
        height * 0.38f,
        height * 0.56f,
        height * 0.74f
    };
    const float zoomLevelY[] = {
        height * 0.22f,
        height * 0.40f,
        height * 0.58f,
        height * 0.76f
    };
    const float nodeRadius = zoomed ? 62.f : 48.f;

    root.setRadius(nodeRadius);
    root.setOrigin({nodeRadius, nodeRadius});
    root.setPosition({width * 0.50f, height * (zoomed ? 1.15f : 0.85f)});
    root.setScale({1.f, 1.f});

    const float labelWidth = std::min(zoomed ? 250.f : 190.f, width * (zoomed ? 0.34f : 0.24f));
    const float labelHeight = std::min(zoomed ? 64.f : 54.f, height * (zoomed ? 0.09f : 0.08f));
    for (std::size_t era = 0; era < eraLabels.size(); ++era)
    {
        const bool currentEra = zoomed && *focusedEra == eraValues[era];
        const float columnX = currentEra ? width * 0.50f : columnPositions[era];
        eraPositions[era] = {
            columnX,
            height * (zoomed ? 0.11f : 0.09f)
        };
        eraLabels[era].setSize({labelWidth, labelHeight});
        eraLabels[era].setOrigin({labelWidth * 0.5f, labelHeight * 0.5f});
        eraLabels[era].setPosition(eraPositions[era]);

        for (std::size_t level = 0; level < levels[era].size(); ++level)
        {
            levelPositions[era][level] = {
                columnX,
                zoomed ? zoomLevelY[level] : fullLevelY[level]
            };
            levels[era][level].setRadius(nodeRadius);
            levels[era][level].setOrigin({nodeRadius, nodeRadius});
            levels[era][level].setPosition(levelPositions[era][level]);
        }
        for (std::size_t level = getLevelNodeCount(game, eraValues[era]);
             level < levels[era].size();
             ++level)
        {
            levels[era][level].setRadius(0.f);
        }
    }
}

void LevelSelectionMenu::updateNodeColors()
{
    if (game == nullptr)
    {
        return;
    }

    const bool allUnlocked = game->areAllLevelsUnlocked();
    const LevelEra eraValues[] = {
        LevelEra::Past,
        LevelEra::Present,
        LevelEra::Future
    };
    const LevelTree& tree = game->getLevelTree();
    const auto* finalBoss =
        tree.get_node(LevelInfo::Type::FinalBoss, LevelEra::None);
    const bool finalBossCompleted =
        finalBoss != nullptr && finalBoss->get_key().completed;
    const bool finalBossAvailable =
        (allUnlocked || tree.can_fight_final_boss()) &&
        finalBoss != nullptr && finalBoss->get_key().has_state();
    root.setFillColor(
        finalBossCompleted
            ? CompletedNodeColor
            : (finalBossAvailable
                   ? AvailableNodeColor
                   : UnavailableNodeColor));
    root.setOutlineColor(
        allUnlocked && finalBossAvailable
            ? sf::Color(255, 215, 60)
            : sf::Color(245, 245, 250));
    root.setOutlineThickness(2.f);

    for (std::size_t eraIndex = 0; eraIndex < levels.size(); ++eraIndex)
    {
        const LevelEra era = eraValues[eraIndex];
        const auto* nextLevel = tree.get_next_level(era);
        const bool eraCompleted = tree.is_era_completed(era);
        const auto* miniBoss = tree.get_mini_boss(era);
        const bool miniBossAvailable =
            miniBoss != nullptr && miniBoss->get_key().has_state() &&
            (allUnlocked || tree.can_fight_mini_boss(era));

        eraLabels[eraIndex].setFillColor(
            eraCompleted
                ? CompletedNodeColor
                : ((nextLevel != nullptr && nextLevel->get_key().has_state()) ||
                           miniBossAvailable
                       ? AvailableNodeColor
                       : UnavailableNodeColor));
        eraLabels[eraIndex].setOutlineColor(sf::Color(235, 235, 245));
        eraLabels[eraIndex].setOutlineThickness(2.f);

        const std::size_t levelCount =
            static_cast<std::size_t>(tree.get_levels_per_era(era));
        for (std::size_t levelIndex = 0;
             levelIndex <= levelCount;
             ++levelIndex)
        {
            const int number = static_cast<int>(levelIndex) + 1;
            const auto* node = levelIndex < levelCount
                ? tree.get_node(LevelInfo::Type::Level, era, number)
                : miniBoss;
            const bool completed =
                node != nullptr && node->get_key().completed;
            const bool available = levelIndex < levelCount
                ? (allUnlocked && node != nullptr && node->get_key().has_state()) ||
                      (nextLevel != nullptr &&
                       nextLevel->get_key().number == number &&
                       nextLevel->get_key().has_state())
                : miniBossAvailable;

            levels[eraIndex][levelIndex].setFillColor(
                completed
                    ? CompletedNodeColor
                    : (available ? AvailableNodeColor : UnavailableNodeColor));
            levels[eraIndex][levelIndex].setOutlineColor(
                allUnlocked && available
                    ? sf::Color(255, 215, 60)
                    : sf::Color(245, 245, 250));
            levels[eraIndex][levelIndex].setOutlineThickness(2.f);
        }
    }
}

void LevelSelectionMenu::updateNodePulse()
{
    const float pulseScale = 1.f + 0.1f * std::sin(pulseTimer * 2.f);
    root.setScale({pulseScale, pulseScale});

    for (std::size_t era = 0; era < levels.size(); ++era)
    {
        for (std::size_t level = 0; level < levels[era].size(); ++level)
        {
            levels[era][level].setScale({pulseScale, pulseScale});
        }
    }
}

void LevelSelectionMenu::drawConnection(
    sf::Vector2f start,
    sf::Vector2f end)
{
    const float dx = end.x - start.x;
    const float dy = end.y - start.y;
    const float length = std::sqrt(dx * dx + dy * dy);
    const float angle = std::atan2(dy, dx) * 180.f / 3.14159265f;

    sf::RectangleShape line({length, 2.f});
    line.setOrigin({0.f, 1.f});
    line.setPosition(start);
    line.setRotation(sf::degrees(angle));
    line.setFillColor(sf::Color::White);
    window->draw(line);
}

int LevelSelectionMenu::getSelectedNode(sf::Vector2f mousePosition) const
{
    if (!focusedEra.has_value() &&
        root.getGlobalBounds().contains(mousePosition))
    {
        return 0;
    }

    const LevelEra eraValues[] = {
        LevelEra::Past,
        LevelEra::Present,
        LevelEra::Future
    };
    for (std::size_t era = 0; era < levels.size(); ++era)
    {
        for (std::size_t level = 0;
             level < getLevelNodeCount(game, eraValues[era]);
             ++level)
        {
            if (levels[era][level].getGlobalBounds().contains(mousePosition))
            {
                return 1 + static_cast<int>(era * levels[era].size() + level);
            }
        }
    }

    return -1;
}

void LevelSelectionMenu::updateHover()
{
    const sf::Vector2i mouse = sf::Mouse::getPosition(*window);
    const int selected = getSelectedNode({
        static_cast<float>(mouse.x),
        static_cast<float>(mouse.y)
    });

    const float baseRadius = focusedEra.has_value() ? 62.f : 48.f;
    const float rootRadius = selected == 0 ? baseRadius + 6.f : baseRadius;
    root.setRadius(rootRadius);
    root.setOrigin({rootRadius, rootRadius});
    root.setPosition({
        static_cast<float>(window->getSize().x) * 0.50f,
        static_cast<float>(window->getSize().y) *
            (focusedEra.has_value() ? 1.15f : 0.85f)
    });

    const LevelEra eraValues[] = {
        LevelEra::Past,
        LevelEra::Present,
        LevelEra::Future
    };
    for (std::size_t era = 0; era < levels.size(); ++era)
    {
        for (std::size_t level = 0;
             level < getLevelNodeCount(game, eraValues[era]);
             ++level)
        {
            sf::CircleShape& node = levels[era][level];
            const int nodeId =
                1 + static_cast<int>(era * levels[era].size() + level);
            const float radius =
                selected == nodeId ? baseRadius + 6.f : baseRadius;
            node.setRadius(radius);
            node.setOrigin({radius, radius});
            node.setPosition(levelPositions[era][level]);
        }
    }
}

void LevelSelectionMenu::update(float deltaTime)
{
    animationTimer += deltaTime;
    while (animationTimer >= GameConfig::LevelMap::FrameDuration)
    {
        animationTimer -= GameConfig::LevelMap::FrameDuration;
        currentFrame =
            (currentFrame + 1) % GameConfig::LevelMap::FrameCount;

        const sf::Vector2u textureSize = backgroundTexture.getSize();
        backgroundSprite.setTextureRect(
            sf::IntRect(
                {currentFrame * GameConfig::LevelMap::FrameWidth, 0},
                {
                    GameConfig::LevelMap::FrameWidth,
                    static_cast<int>(textureSize.y)
                }));
    }

    updateNodeColors();
    updateHover();
    pulseTimer += deltaTime;
    updateNodePulse();
}

void LevelSelectionMenu::handleEvent(sf::Event& event)
{
    if (game != nullptr && game->processCheatEvent(event))
    {
        updateNodeColors();
        return;
    }

    if (event.is<sf::Event::Resized>())
    {
        updateBackgroundScale();
        initializeTree();
        updateNodeColors();
        return;
    }

    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
    {
        if ((keyPressed->code == sf::Keyboard::Key::Escape ||
             keyPressed->code == sf::Keyboard::Key::M) &&
            game != nullptr)
        {
            game->popState();
            return;
        }
    }

    const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
    if (mouseEvent == nullptr ||
        mouseEvent->button != sf::Mouse::Button::Left ||
        game == nullptr)
    {
        return;
    }

    const sf::Vector2f mousePosition(
        static_cast<float>(mouseEvent->position.x),
        static_cast<float>(mouseEvent->position.y));
    const int selected = getSelectedNode(mousePosition);
   
    if (selected == 0 && !focusedEra.has_value())
    {
        const auto* finalBoss = game->getLevelTree().get_node(
            LevelInfo::Type::FinalBoss,
            LevelEra::None);
        if ((game->areAllLevelsUnlocked() || game->canFightFinalBoss()) &&
            finalBoss != nullptr && finalBoss->get_key().has_state())
        {
            game->popState();
            game->startFinalBoss();
        }
        return;
    }
    if (selected < 1)
    {
        return;
    }

    const int eraIndex = focusedEra.has_value()
        ? (focusedEra == LevelEra::Past ? 0
           : focusedEra == LevelEra::Present ? 1
           : 2)
        : (selected - 1) / 4;
    const int stageIndex = (selected - 1) % 4;
    const LevelEra eraValues[] = {
        LevelEra::Past,
        LevelEra::Present,
        LevelEra::Future
    };
    const LevelEra era = eraValues[eraIndex];
    if (stageIndex < game->getLevelTree().get_levels_per_era(era))
    {
        const int levelNumber = stageIndex + 1;
        const LevelTree& tree = game->getLevelTree();
        const auto* selectedLevel = tree.get_node(
            LevelInfo::Type::Level,
            era,
            levelNumber);
        const auto* nextLevel = tree.get_next_level(era);
        const bool unlockedByCheat =
            game->areAllLevelsUnlocked() &&
            selectedLevel != nullptr &&
            selectedLevel->get_key().has_state();
        const bool normallyAvailable =
            nextLevel != nullptr &&
            nextLevel->get_key().number == levelNumber &&
            nextLevel->get_key().has_state();
        if (!unlockedByCheat && !normallyAvailable)
        {
            return;
        }

        game->popState();
        game->startLevel(era, levelNumber);
        return;
    }

    const auto* miniBoss = game->getLevelTree().get_mini_boss(era);
    if (miniBoss != nullptr && miniBoss->get_key().has_state() &&
        (game->areAllLevelsUnlocked() ||
         game->getLevelTree().can_fight_mini_boss(era)))
    {
        game->popState();
        game->startMiniBoss(era);
    }


}

void LevelSelectionMenu::drawPixelText(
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
        const std::uint8_t* glyph = getTreeGlyph(text[index]);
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

void LevelSelectionMenu::draw()
{
    window->draw(backgroundSprite);

    const std::size_t focusedIndex = focusedEra.has_value()
        ? (*focusedEra == LevelEra::Past ? 0
           : *focusedEra == LevelEra::Present ? 1
           : 2)
        : levels.size();
    const sf::Vector2f rootPosition = root.getPosition();
    const LevelEra eraValues[] = {
        LevelEra::Past,
        LevelEra::Present,
        LevelEra::Future
    };
    for (std::size_t era = 0; era < eraPositions.size(); ++era)
    {
        if (focusedEra.has_value() && era != focusedIndex)
        {
            continue;
        }

        const std::size_t nodeCount =
            getLevelNodeCount(game, eraValues[era]);
        drawConnection(
            {eraPositions[era].x, eraPositions[era].y + eraLabels[era].getSize().y * 0.5f},
            levelPositions[era][0]);
        for (std::size_t level = 1; level < nodeCount; ++level)
        {
            drawConnection(
                levelPositions[era][level - 1],
                levelPositions[era][level]);
        }
        if (!focusedEra.has_value())
        {
            drawConnection(levelPositions[era][nodeCount - 1], rootPosition);
        }
    }

    if (!focusedEra.has_value())
    {
        drawNodeGlow(*window, root);
    }
    for (std::size_t era = 0; era < levels.size(); ++era)
    {
        if (focusedEra.has_value() && era != focusedIndex)
        {
            continue;
        }
        for (std::size_t level = 0;
             level < getLevelNodeCount(game, eraValues[era]);
             ++level)
        {
            drawNodeGlow(*window, levels[era][level]);
        }
    }

    if (!focusedEra.has_value())
    {
        window->draw(root);
        drawPixelText("JEFE", root.getPosition(), 3.f, sf::Color(25, 28, 38));
    }

    const std::string eraNames[] = {"PASADO", "PRESENTE", "FUTURO"};
    for (std::size_t era = 0; era < levels.size(); ++era)
    {
        if (focusedEra.has_value() && era != focusedIndex)
        {
            continue;
        }

        window->draw(eraLabels[era]);
        drawPixelText(
            eraNames[era],
            eraPositions[era],
            era == 1 ? 2.2f : 2.7f,
            sf::Color(25, 28, 38));

        const std::size_t levelCount =
            game == nullptr
                ? 2
                : static_cast<std::size_t>(
                      game->getLevelTree().get_levels_per_era(eraValues[era]));
        for (std::size_t level = 0; level <= levelCount; ++level)
        {
            window->draw(levels[era][level]);
            drawPixelText(
                level < levelCount
                    ? "NIVEL " + std::to_string(level + 1)
                    : "MINI-JEFE",
                levelPositions[era][level],
                level < levelCount ? 1.8f : 1.55f,
                sf::Color(25, 28, 38));
        }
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
