#include "include/States/CreditsState.hpp"
#include "include/Game.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>

namespace
{
constexpr float Pi = 3.14159265359f;

const std::uint8_t* getCreditGlyph5x7(char rawChar)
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
    static constexpr std::uint8_t DOT[7] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C};
    static constexpr std::uint8_t SLASH[7] = {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10};
    static constexpr std::uint8_t BANG[7] = {0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04};
    static constexpr std::uint8_t PLUS[7] = {0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00};
    static constexpr std::uint8_t SPACE[7] = {0, 0, 0, 0, 0, 0, 0};

    switch (c)
    {
        case '0': return D0; case '1': return D1; case '2': return D2;
        case '3': return D3; case '4': return D4; case '5': return D5;
        case '6': return D6; case '7': return D7; case '8': return D8;
        case '9': return D9; case 'A': return A; case 'B': return B;
        case 'C': return C; case 'D': return D; case 'E': return E;
        case 'F': return F; case 'G': return G; case 'H': return H;
        case 'I': return I; case 'J': return J; case 'K': return K;
        case 'L': return L; case 'M': return M; case 'N': return N;
        case 'O': return O; case 'P': return P; case 'Q': return Q;
        case 'R': return R; case 'S': return S; case 'T': return T;
        case 'U': return U; case 'V': return V; case 'W': return W;
        case 'X': return X; case 'Y': return Y; case 'Z': return Z;
        case '-': return MINUS; case ':': return COLON; case '.': return DOT;
        case '/': return SLASH; case '!': return BANG; case '+': return PLUS;
        default: return SPACE;
    }
}
}

CreditsState::CreditsState(sf::RenderWindow* window, Game* game)
    : State(window, game)
{
    if (game != nullptr)
    {
        game->getAudioManager().playMusic("creditos");
    }

    ignoreEnterUntilRelease =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter);
    initializeScene();
    initializeCredits();
    scrollY = static_cast<float>(window->getSize().y) * 0.32f;
}

void CreditsState::initializeScene()
{
    // Relojes flotantes en 3 capas (estilo Alicia a traves del espejo)
    struct ClockPreset
    {
        float x;
        float y;
        float radius;
        int layer;
        float dir;
        bool pendulum;
        bool gear;
    };

    static constexpr ClockPreset Presets[] = {
        // Capa 0: fondo lejano
        {0.10f, 0.22f, 44.f, 0, -1.f, false, true},
        {0.26f, 0.72f, 38.f, 0,  1.f, false, false},
        {0.42f, 0.16f, 48.f, 0, -1.f, true,  true},
        {0.58f, 0.84f, 42.f, 0,  1.f, false, true},
        {0.75f, 0.24f, 46.f, 0, -1.f, false, false},
        {0.91f, 0.68f, 40.f, 0,  1.f, true,  true},
        {0.18f, 0.48f, 34.f, 0,  1.f, false, true},
        {0.84f, 0.44f, 36.f, 0, -1.f, false, false},

        // Capa 1: plano intermedio
        {0.08f, 0.64f, 70.f, 1,  1.f, true,  true},
        {0.22f, 0.18f, 62.f, 1, -1.f, false, true},
        {0.34f, 0.86f, 66.f, 1,  1.f, false, false},
        {0.67f, 0.14f, 68.f, 1, -1.f, true,  true},
        {0.79f, 0.78f, 64.f, 1,  1.f, false, true},
        {0.92f, 0.26f, 72.f, 1, -1.f, true,  false},

        // Capa 2: relojes grandes laterales en primer plano
        {0.07f, 0.28f, 108.f, 2, -1.f, true,  true},
        {0.14f, 0.86f,  96.f, 2,  1.f, false, true},
        {0.93f, 0.56f, 114.f, 2,  1.f, true,  true},
        {0.87f, 0.12f,  92.f, 2, -1.f, false, true}
    };

    clocks.clear();
    for (std::size_t i = 0; i < sizeof(Presets) / sizeof(Presets[0]); ++i)
    {
        const ClockPreset& p = Presets[i];
        const float seed = static_cast<float>(i) * 1.37f;

        sf::Color rim;
        sf::Color face;
        sf::Color hand;
        if (p.layer == 0)
        {
            rim = sf::Color(115, 92, 58, 125);
            face = sf::Color(26, 22, 34, 130);
            hand = sf::Color(180, 152, 95, 145);
        }
        else if (p.layer == 1)
        {
            rim = sf::Color(196, 154, 78, 190);
            face = sf::Color(36, 30, 44, 185);
            hand = sf::Color(242, 212, 136, 210);
        }
        else
        {
            rim = sf::Color(235, 192, 98, 225);
            face = sf::Color(238, 226, 196, 205);
            hand = sf::Color(38, 26, 22, 235);
        }

        clocks.append(FloatingClock{
            {p.x, p.y},
            p.radius,
            8.f + static_cast<float>(p.layer) * 6.f,
            0.55f + 0.14f * std::fmod(seed, 3.f),
            seed,
            6.f + static_cast<float>(p.layer) * 4.f,
            0.35f + 0.10f * std::fmod(seed * 1.7f, 2.5f),
            std::fmod(seed * 47.f, 360.f),
            std::fmod(seed * 113.f, 360.f),
            std::fmod(seed * 211.f, 360.f),
            p.dir * (6.f + static_cast<float>(i % 5) * 2.5f),
            p.dir * (28.f + static_cast<float>(i % 4) * 9.f),
            p.dir * (95.f + static_cast<float>(i % 6) * 22.f),
            p.layer,
            p.pendulum,
            p.gear,
            seed * 20.f,
            -p.dir * (18.f + static_cast<float>(i % 4) * 7.f),
            rim,
            face,
            hand
        });
    }

    particles.clear();
    for (int i = 0; i < 42; ++i)
    {
        const float fi = static_cast<float>(i);
        particles.append(DustParticle{
            {
                std::fmod(fi * 0.173f + 0.05f, 1.f),
                std::fmod(fi * 0.291f + 0.11f, 1.f)
            },
            0.015f + static_cast<float>(i % 5) * 0.008f,
            1.5f + static_cast<float>(i % 3) * 1.1f,
            fi * 0.9f
        });
    }
}

void CreditsState::initializeCredits()
{
    const sf::Color titleGold(255, 224, 128);
    const sf::Color sectionCyan(165, 225, 255);
    const sf::Color nameWhite(248, 245, 236);
    const sf::Color subtleCream(210, 198, 174);

    lines.clear();
    lines.append({"CHRONOCRAT", 7.2f, 26.f, titleGold});
    lines.append({"EL TIEMPO HA SIDO RESTAURADO", 2.8f, 95.f, sectionCyan});

    lines.append({"UN JUEGO CREADO POR", 2.8f, 24.f, sectionCyan});
    lines.append({"KEVIN VALERO", 4.0f, 16.f, nameWhite});
    lines.append({"GERARDO RINCON", 4.0f, 16.f, nameWhite});
    lines.append({"YUJAIZA MARQUEZ", 4.0f, 82.f, nameWhite});

    lines.append({"ARTE, SPRITES Y DIRECCION VISUAL", 2.8f, 24.f, sectionCyan});
    lines.append({"YUJAIZA MARQUEZ", 3.8f, 14.f, nameWhite});
    lines.append({"SPRITES Y ARTE PRINCIPAL", 2.1f, 30.f, subtleCream});
    lines.append({"GERARDO RINCON - KEVIN VALERO", 3.0f, 14.f, nameWhite});
    lines.append({"EFECTOS VISUALES Y ESCENARIOS", 2.1f, 82.f, subtleCream});

    lines.append({"PROGRAMACION Y ARQUITECTURA", 2.8f, 24.f, sectionCyan});
    lines.append({"GERARDO RINCON", 3.8f, 16.f, nameWhite});
    lines.append({"KEVIN VALERO", 3.8f, 16.f, nameWhite});
    lines.append({"YUJAIZA MARQUEZ", 3.8f, 82.f, nameWhite});


    lines.append({"DISENO DE NIVELES Y JEFES", 2.8f, 24.f, sectionCyan});
    lines.append({"GERARDO RINCON", 3.5f, 14.f, nameWhite});
    lines.append({"KEVIN VALERO", 3.5f, 14.f, nameWhite});
    lines.append({"YUJAIZA MARQUEZ", 3.5f, 82.f, nameWhite});

    lines.append({"TECNOLOGIA", 2.8f, 24.f, sectionCyan});
    lines.append({"C++17 - SFML 3 - DESIGNAR", 2.6f, 92.f, subtleCream});

    lines.append({"GRACIAS POR JUGAR!", 4.8f, 28.f, titleGold});
    lines.append({"CHRONOCRAT - 2026", 2.6f, 40.f, sectionCyan});

    totalCreditsHeight = 0.f;
    for (std::size_t i = 0; i < lines.size(); ++i)
    {
        totalCreditsHeight += 7.f * lines[i].pixelSize + lines[i].spacingAfter;
    }
}

void CreditsState::requestReturnToMenu()
{
    if (exitRequested || game == nullptr)
    {
        return;
    }

    exitRequested = true;
    if (!game->isTransitioning())
    {
        startReturnTransition();
    }
}

void CreditsState::startReturnTransition()
{
    if (game == nullptr || game->isTransitioning())
    {
        return;
    }

    const sf::Vector2u winSize = window->getSize();
    game->startIrisTransition(
        {static_cast<float>(winSize.x) * 0.5f, static_cast<float>(winSize.y) * 0.5f},
        [g = game]()
        {
            g->returnToMainMenu();
        },
        0.55f,
        0.45f);
}

void CreditsState::handleEvent(sf::Event& event)
{
    if (const auto* keyReleased = event.getIf<sf::Event::KeyReleased>())
    {
        if (keyReleased->code == sf::Keyboard::Key::Enter)
        {
            ignoreEnterUntilRelease = false;
        }
        return;
    }

    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed == nullptr)
    {
        return;
    }

    if (keyPressed->code == sf::Keyboard::Key::Escape ||
        (keyPressed->code == sf::Keyboard::Key::Enter &&
         !ignoreEnterUntilRelease))
    {
        requestReturnToMenu();
    }
}

void CreditsState::update(float deltaTime)
{
    if (exitRequested && game != nullptr && !game->isTransitioning())
    {
        startReturnTransition();
    }

    const float dt = std::min(std::max(0.f, deltaTime), 0.05f);
    elapsedTime += dt;

    const float speedMultiplier =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ? 2.8f : 1.f;
    scrollY -= 62.f * speedMultiplier * dt;

    for (std::size_t i = 0; i < clocks.size(); ++i)
    {
        FloatingClock& clock = clocks[i];
        clock.hourAngle = std::fmod(clock.hourAngle + clock.hourSpeed * dt + 360.f, 360.f);
        clock.minuteAngle = std::fmod(clock.minuteAngle + clock.minuteSpeed * dt + 360.f, 360.f);
        clock.secondAngle = std::fmod(clock.secondAngle + clock.secondSpeed * dt + 360.f, 360.f);
        clock.gearAngle = std::fmod(clock.gearAngle + clock.gearSpeed * dt + 360.f, 360.f);
    }

    for (std::size_t i = 0; i < particles.size(); ++i)
    {
        DustParticle& p = particles[i];
        p.normalizedPos.y -= p.riseSpeed * dt;
        if (p.normalizedPos.y < -0.02f)
        {
            p.normalizedPos.y = 1.02f;
        }
    }
    if (scrollY + totalCreditsHeight < -80.f)
    {
        requestReturnToMenu();
    }
}

void CreditsState::drawBackground(const sf::Vector2u& winSize)
{
    const float w = static_cast<float>(winSize.x);
    const float h = static_cast<float>(winSize.y);

    // Fondo nocturno profundo con degradado sutil azul-indigo
    sf::VertexArray backdrop(sf::PrimitiveType::TriangleStrip, 4);
    backdrop[0].position = {0.f, 0.f};
    backdrop[0].color = sf::Color(8, 10, 24);
    backdrop[1].position = {w, 0.f};
    backdrop[1].color = sf::Color(12, 14, 32);
    backdrop[2].position = {0.f, h};
    backdrop[2].color = sf::Color(20, 14, 34);
    backdrop[3].position = {w, h};
    backdrop[3].color = sf::Color(10, 10, 22);
    window->draw(backdrop);

    // Anillos temporales girando suavemente en el centro
    for (int i = 0; i < 3; ++i)
    {
        const float r = std::min(w, h) * (0.28f + static_cast<float>(i) * 0.16f);
        sf::CircleShape ring(r, 64);
        ring.setOrigin({r, r});
        ring.setPosition({w * 0.5f, h * 0.5f});
        ring.setFillColor(sf::Color::Transparent);
        ring.setOutlineThickness(1.5f);
        ring.setOutlineColor(sf::Color(195, 165, 95, static_cast<std::uint8_t>(26 - i * 6)));
        window->draw(ring);
    }

    // Polvo dorado flotante
    for (std::size_t i = 0; i < particles.size(); ++i)
    {
        const DustParticle& p = particles[i];
        const float twinkle = 0.45f + 0.55f * std::sin(elapsedTime * 2.4f + p.twinklePhase);
        sf::CircleShape dot(p.radius);
        dot.setOrigin({p.radius, p.radius});
        dot.setPosition({p.normalizedPos.x * w, p.normalizedPos.y * h});
        dot.setFillColor(sf::Color(255, 224, 142, static_cast<std::uint8_t>(twinkle * 135.f)));
        window->draw(dot);
    }
}

void CreditsState::drawClock(const FloatingClock& clock, const sf::Vector2u& winSize)
{
    const float w = static_cast<float>(winSize.x);
    const float h = static_cast<float>(winSize.y);
    const float scale = std::min(w / 1920.f, h / 1080.f);
    const float r = clock.radius * std::max(0.65f, scale);

    const sf::Vector2f center{
        clock.baseNormalizedPos.x * w +
            std::sin(elapsedTime * clock.swaySpeed + clock.bobPhase) * clock.swayAmplitude,
        clock.baseNormalizedPos.y * h +
            std::sin(elapsedTime * clock.bobSpeed + clock.bobPhase) * clock.bobAmplitude
    };

    // Engranaje decorativo detras del reloj
    if (clock.hasGear)
    {
        const float gearR = r * 1.12f;
        const sf::Vector2f gearCenter{center.x + r * 0.48f, center.y - r * 0.36f};
        const std::uint8_t gearAlpha = static_cast<std::uint8_t>(clock.rimColor.a * 0.55f);
        const sf::Color gearColor(clock.rimColor.r, clock.rimColor.g, clock.rimColor.b, gearAlpha);

        sf::CircleShape gearRing(gearR * 0.62f, 24);
        gearRing.setOrigin({gearR * 0.62f, gearR * 0.62f});
        gearRing.setPosition(gearCenter);
        gearRing.setFillColor(sf::Color::Transparent);
        gearRing.setOutlineThickness(r * 0.12f);
        gearRing.setOutlineColor(gearColor);
        window->draw(gearRing);

        constexpr int Teeth = 10;
        for (int t = 0; t < Teeth; ++t)
        {
            const float angleDeg = clock.gearAngle + static_cast<float>(t) * (360.f / Teeth);
            const float angleRad = angleDeg * Pi / 180.f;
            sf::RectangleShape tooth({r * 0.14f, r * 0.20f});
            tooth.setOrigin({r * 0.07f, r * 0.10f});
            tooth.setPosition({
                gearCenter.x + std::cos(angleRad) * (gearR * 0.72f),
                gearCenter.y + std::sin(angleRad) * (gearR * 0.72f)
            });
            tooth.setRotation(sf::degrees(angleDeg + 90.f));
            tooth.setFillColor(gearColor);
            window->draw(tooth);
        }
    }

    // Pendulo oscilando debajo del reloj
    if (clock.hasPendulum)
    {
        const float swingDeg = std::sin(elapsedTime * 2.2f + clock.bobPhase) * 20.f;
        const float swingRad = (swingDeg + 90.f) * Pi / 180.f;
        const float rodLen = r * 1.45f;
        const sf::Vector2f pivot{center.x, center.y + r * 0.85f};

        sf::RectangleShape rod({std::max(2.f, r * 0.05f), rodLen});
        rod.setOrigin({rod.getSize().x * 0.5f, 0.f});
        rod.setPosition(pivot);
        rod.setRotation(sf::degrees(swingDeg));
        rod.setFillColor(clock.rimColor);
        window->draw(rod);

        const float bobR = r * 0.22f;
        sf::CircleShape bob(bobR);
        bob.setOrigin({bobR, bobR});
        bob.setPosition({
            pivot.x - std::cos(swingRad) * rodLen,
            pivot.y + std::sin(swingRad) * rodLen
        });
        bob.setFillColor(clock.rimColor);
        bob.setOutlineThickness(2.f);
        bob.setOutlineColor(sf::Color(55, 38, 18, clock.rimColor.a));
        window->draw(bob);
    }

    // Aro exterior y esfera del reloj
    sf::CircleShape face(r, 40);
    face.setOrigin({r, r});
    face.setPosition(center);
    face.setFillColor(clock.faceColor);
    face.setOutlineThickness(std::max(2.5f, r * 0.09f));
    face.setOutlineColor(clock.rimColor);
    window->draw(face);

    // Aro interior decorativo
    const float innerR = r * 0.84f;
    sf::CircleShape innerRim(innerR, 36);
    innerRim.setOrigin({innerR, innerR});
    innerRim.setPosition(center);
    innerRim.setFillColor(sf::Color::Transparent);
    innerRim.setOutlineThickness(std::max(1.f, r * 0.025f));
    innerRim.setOutlineColor(sf::Color(clock.rimColor.r, clock.rimColor.g, clock.rimColor.b,
                                       static_cast<std::uint8_t>(clock.rimColor.a * 0.7f)));
    window->draw(innerRim);

    // 12 marcas de horas
    for (int hMark = 0; hMark < 12; ++hMark)
    {
        const float deg = static_cast<float>(hMark) * 30.f;
        const float rad = deg * Pi / 180.f;
        const bool major = (hMark % 3 == 0);
        const float tickLen = major ? r * 0.19f : r * 0.11f;
        const float tickW = major ? std::max(2.5f, r * 0.055f) : std::max(1.5f, r * 0.03f);

        sf::RectangleShape tick({tickW, tickLen});
        tick.setOrigin({tickW * 0.5f, tickLen * 0.5f});
        tick.setPosition({
            center.x + std::cos(rad) * (r * 0.72f),
            center.y + std::sin(rad) * (r * 0.72f)
        });
        tick.setRotation(sf::degrees(deg + 90.f));
        tick.setFillColor(clock.handColor);
        window->draw(tick);
    }

    // Manecilla de horas
    sf::RectangleShape hourHand({std::max(2.5f, r * 0.075f), r * 0.46f});
    hourHand.setOrigin({hourHand.getSize().x * 0.5f, hourHand.getSize().y * 0.85f});
    hourHand.setPosition(center);
    hourHand.setRotation(sf::degrees(clock.hourAngle));
    hourHand.setFillColor(clock.handColor);
    window->draw(hourHand);

    // Manecilla de minutos
    sf::RectangleShape minuteHand({std::max(2.f, r * 0.05f), r * 0.68f});
    minuteHand.setOrigin({minuteHand.getSize().x * 0.5f, minuteHand.getSize().y * 0.88f});
    minuteHand.setPosition(center);
    minuteHand.setRotation(sf::degrees(clock.minuteAngle));
    minuteHand.setFillColor(clock.handColor);
    window->draw(minuteHand);

    // Segundero rojo/dorado
    sf::RectangleShape secondHand({std::max(1.2f, r * 0.025f), r * 0.74f});
    secondHand.setOrigin({secondHand.getSize().x * 0.5f, secondHand.getSize().y * 0.82f});
    secondHand.setPosition(center);
    secondHand.setRotation(sf::degrees(clock.secondAngle));
    secondHand.setFillColor(sf::Color(210, 62, 58, clock.handColor.a));
    window->draw(secondHand);

    // Perno central
    const float pinR = std::max(2.5f, r * 0.07f);
    sf::CircleShape pin(pinR);
    pin.setOrigin({pinR, pinR});
    pin.setPosition(center);
    pin.setFillColor(clock.rimColor);
    window->draw(pin);
}

void CreditsState::draw()
{
    window->setView(window->getDefaultView());
    const sf::Vector2u winSize = window->getSize();
    const float w = static_cast<float>(winSize.x);
    const float h = static_cast<float>(winSize.y);

    drawBackground(winSize);

    // Dibujar relojes ordenados por profundidad (0 -> 1 -> 2)
    for (int layer = 0; layer <= 2; ++layer)
    {
        for (std::size_t i = 0; i < clocks.size(); ++i)
        {
            if (clocks[i].depthLayer == layer)
            {
                drawClock(clocks[i], winSize);
            }
        }
    }

    // Banda central semitransparente para lectura nitida de los creditos
    const float bandW = std::min(w * 0.62f, 920.f);
    sf::RectangleShape centerVeil({bandW, h});
    centerVeil.setPosition({(w - bandW) * 0.5f, 0.f});
    centerVeil.setFillColor(sf::Color(8, 10, 20, 148));
    window->draw(centerVeil);

    // Lineas de creditos subiendo
    float cursorY = scrollY;
    for (std::size_t i = 0; i < lines.size(); ++i)
    {
        const CreditLine& line = lines[i];
        const float lineHeight = 7.f * line.pixelSize;
        if (cursorY + lineHeight >= -40.f && cursorY <= h + 40.f)
        {
            drawPixelText(
                line.text,
                {w * 0.5f, cursorY + lineHeight * 0.5f},
                line.pixelSize,
                line.color);
        }
        cursorY += lineHeight + line.spacingAfter;
    }

    // Indicacion discreta inferior
    drawPixelText(
        "ESPACIO ACELERAR  //  ESC O ENTER SALIR",
        {w * 0.5f, h - 30.f},
        1.9f,
        sf::Color(220, 212, 188, 185));
}

void CreditsState::drawPixelText(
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
    const float totalWidth = static_cast<float>(text.size()) * charAdvance - pixelSize;
    const float totalHeight = 7.f * pixelSize;
    const sf::Vector2f topLeft{
        center.x - totalWidth * 0.5f,
        center.y - totalHeight * 0.5f
    };

    sf::RectangleShape shadowPx({pixelSize, pixelSize});
    shadowPx.setFillColor(sf::Color(0, 0, 0, static_cast<std::uint8_t>(color.a * 0.7f)));
    sf::RectangleShape px({pixelSize, pixelSize});
    px.setFillColor(color);

    for (std::size_t i = 0; i < text.size(); ++i)
    {
        const std::uint8_t* glyph = getCreditGlyph5x7(text[i]);
        const float charX = topLeft.x + static_cast<float>(i) * charAdvance;

        for (int row = 0; row < 7; ++row)
        {
            for (int col = 0; col < 5; ++col)
            {
                if ((glyph[row] & (1 << (4 - col))) != 0)
                {
                    const float x = charX + static_cast<float>(col) * pixelSize;
                    const float y = topLeft.y + static_cast<float>(row) * pixelSize;
                    shadowPx.setPosition({x + pixelSize * 0.5f, y + pixelSize * 0.5f});
                    window->draw(shadowPx);
                    px.setPosition({x, y});
                    window->draw(px);
                }
            }
        }
    }
}