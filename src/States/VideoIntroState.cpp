#include "include/States/VideoIntroState.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <filesystem>

namespace
{
constexpr float Pi = 3.14159265359f;
constexpr float CharactersPerSecond = 34.f;
constexpr float FadeSpeed = 520.f;

const std::uint8_t* getCinemaGlyph5x7(char rawChar)
{
    const char c = static_cast<char>(
        std::toupper(static_cast<unsigned char>(rawChar)));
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
    static constexpr std::uint8_t DOT[7] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C};
    static constexpr std::uint8_t COMMA[7] = {0x00, 0x00, 0x00, 0x00, 0x04, 0x04, 0x08};
    static constexpr std::uint8_t COLON[7] = {0x00, 0x04, 0x00, 0x00, 0x00, 0x04, 0x00};
    static constexpr std::uint8_t MINUS[7] = {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00};
    static constexpr std::uint8_t BANG[7] = {0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04};
    static constexpr std::uint8_t SLASH[7] = {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10};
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
        case '.': return DOT; case ',': return COMMA; case ':': return COLON;
        case '-': return MINUS; case '!': return BANG; case '/': return SLASH;
        default: return SPACE;
    }
}

std::uint8_t clampAlpha(float value)
{
    return static_cast<std::uint8_t>(std::clamp(value, 0.f, 255.f));
}
}

VideoIntroState::VideoIntroState(sf::RenderWindow* window, Game* game)
    : VideoIntroState(
          window,
          game,
          GameConfig::StoryIntro::ImageDirectory,
          Completion::StartNewGame)
{
}

VideoIntroState::VideoIntroState(
    sf::RenderWindow* window,
    Game* game,
    const std::string& imageDirectory,
    Completion completion)
    : State(window, game),
      completion(completion)
{
    ignoreEnterUntilRelease =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter);

    if (completion == Completion::Credits)
    {
        if (imageDirectory == GameConfig::FinalEnding::BadImageDirectory ||
            imageDirectory.find("malo") != std::string::npos)
        {
            sequenceKind = SequenceKind::BadEnding;
        }
        else
        {
            sequenceKind = SequenceKind::GoodEnding;
        }
    }
    else
    {
        sequenceKind = SequenceKind::Intro;
    }

    if (game != nullptr)
    {
        game->getAudioManager().playMusic(
            sequenceKind == SequenceKind::GoodEnding
                ? "creditos"
                : "intro");
    }

    loadGameAssets();
    initializeScenes();
    initializeMotes();
}

bool VideoIntroState::tryLoadTexture(TextureSlot& slot, const char* path)
{
    if (std::filesystem::exists(path) && slot.texture.loadFromFile(path))
    {
        slot.texture.setSmooth(false);
        slot.loaded = true;
        return true;
    }

    slot.loaded = false;
    return false;
}

void VideoIntroState::loadGameAssets()
{
    // Fondos reales del juego
    tryLoadTexture(
        bgHallOfTime,
        "assets/states/mapa_sala_del_tiempo_6400x704.png");
    tryLoadTexture(bgPrehistory, "assets/era1/prehistoria/prehistoria.png");
    tryLoadTexture(bgMedieval, "assets/era1/medieval/medieval.png");
    tryLoadTexture(bgNightCity, "assets/level_maduro/ciudad_nocturna.png");
    tryLoadTexture(bgDayCity, "assets/level_pandemia/fondo_pandemia_dia.png");
    tryLoadTexture(bgFuture, "assets/futuro/fondo_postapocaliptico_6400x704.png");

    // Sprites reales del heroe
    tryLoadTexture(heroWalk, "assets/personaje_principal_presente/caminando.png");
    tryLoadTexture(heroAttack, "assets/level_pandemia/ataque_golpes.png");
    tryLoadTexture(heroFire, "assets/level_pandemia/personaje_fuego_320x64.png");
    tryLoadTexture(heroDie, "assets/level_pandemia/morir.png");

    // Sprites reales de Zaifractur (Jefe Final)
    tryLoadTexture(bossWalk, "assets/villano/v_caminando.png");
    tryLoadTexture(bossAttack, "assets/villano/ataque_v.png");
    tryLoadTexture(bossJump, "assets/villano/saltando.png");
    tryLoadTexture(bossDie, "assets/villano/muerete_de_villano.png");

    // Enemigos reales de cada era
    tryLoadTexture(enemyDino, "assets/era1/prehistoria/dinosaurio_caminar.png");
    tryLoadTexture(enemyKnight, "assets/era1/medieval/caballero_caminar.png");
    tryLoadTexture(enemyAlien, "assets/level3_present/extraterrestre_atacando_320x64.png");
    tryLoadTexture(enemyRobot, "assets/futuro/robot_caminar.png");
    tryLoadTexture(
        enemyFutureSoldier,
        "assets/futuro/soldado_futurista_disparando_320x64.png");
}

void VideoIntroState::initializeScenes()
{
    scenes.clear();

    if (sequenceKind == SequenceKind::Intro)
    {
        scenes = {
            {
                SceneVisual::GemSanctuary,
                "LA GEMA DEL EQUILIBRIO",
                "EN LA SALA DEL TIEMPO, LA GEMA DEL EQUILIBRIO",
                "MANTUVO EN ARMONIA EL PASADO, EL PRESENTE Y EL FUTURO.",
                3.2f,
                sf::Color(135, 228, 255)
            },
            {
                SceneVisual::ZaifracturAppears,
                "LA SOMBRA DE ZAIFRACTUR",
                "PERO ZAIFRACTUR IRRUMPIO CON UN SOLO DESEO:",
                "RECLAMAR EL CONTROL ABSOLUTO SOBRE TODAS LAS ERAS.",
                3.2f,
                sf::Color(235, 95, 210)
            },
            {
                SceneVisual::GemShatters,
                "EL TIEMPO FRACTURADO",
                "LA GEMA SE QUEBRO EN TRES FRAGMENTOS QUE CAYERON",
                "EN EL PASADO, EL PRESENTE Y EL FUTURO DEVASTADO.",
                3.4f,
                sf::Color(255, 206, 96)
            },
            {
                SceneVisual::TimeRift,
                "LA GRIETA TEMPORAL",
                "EN PLENA NOCHE, UNA GRIETA SE ABRIO ANTE EL VIAJERO",
                "ARRASTRANDOLO HACIA EL CORAZON DE LAS ERAS.",
                3.2f,
                sf::Color(125, 215, 255)
            },
            {
                SceneVisual::DarkNexus,
                "EL NEXO ENTRE ERAS",
                "UNA VOZ LE ENCOMENDO RECUPERAR LOS TRES FRAGMENTOS,",
                "MEJORAR SU EQUIPO Y ENFRENTAR A SUS GUARDIANES.",
                3.4f,
                sf::Color(245, 215, 130)
            },
            {
                SceneVisual::HallOfTime,
                "LA SALA DEL TIEMPO",
                "DETRAS DEL PORTAL FINAL AGUARDA ZAIFRACTUR,",
                "LISTO PARA DESTRUIR A QUIEN INTENTE DETENERLO.",
                3.2f,
                sf::Color(245, 95, 120)
            },
            {
                SceneVisual::TitleCard,
                "CHRONOCRAT",
                "EL DESTINO DEL TIEMPO ESTA EN TUS MANOS.",
                "COMIENZA EL VIAJE.",
                3.0f,
                sf::Color(255, 224, 128)
            }
        };
    }
    else if (sequenceKind == SequenceKind::GoodEnding)
    {
        scenes = {
            {
                SceneVisual::GoodFinalDuel,
                "EL DUELO FINAL",
                "EN EL CORAZON DE LA SALA DEL TIEMPO, EL VIAJERO",
                "RESISTE EL ULTIMO EMBATE DEL PODER DE ZAIFRACTUR.",
                3.2f,
                sf::Color(145, 228, 255)
            },
            {
                SceneVisual::GoodFinalBlow,
                "EL GOLPE FINAL",
                "CON UN IMPACTO DECISIVO, EL ESCUDO DEL VILLANO CEDE",
                "Y ZAIFRACTUR CAE DERROTADO ANTE LA LUZ DEL TIEMPO.",
                3.4f,
                sf::Color(255, 232, 145)
            },
            {
                SceneVisual::GoodGemReunited,
                "LA GEMA REUNIDA",
                "LOS TRES FRAGMENTOS SE ELEVAN EN ARMONIA Y VUELVEN",
                "A FORJAR LA GEMA DEL EQUILIBRIO SIN FISURAS.",
                3.4f,
                sf::Color(130, 238, 255)
            },
            {
                SceneVisual::GoodErasRestored,
                "EQUILIBRIO RESTAURADO",
                "EL PASADO, EL PRESENTE Y EL FUTURO SANAN SUS GRIETAS",
                "Y LOS RELOJES DEL UNIVERSO VUELVEN A GIRAR EN PAZ.",
                3.4f,
                sf::Color(255, 218, 122)
            },
            {
                SceneVisual::GoodPortalHome,
                "DE VUELTA A CASA",
                "UN PORTAL SERENO SE ABRE HACIA TU PROPIA EPOCA.",
                "EL VIAJERO CRUZA EL UMBRAL CON LA MISION CUMPLIDA.",
                3.4f,
                sf::Color(255, 230, 155)
            },
            {
                SceneVisual::GoodClosing,
                "EL TIEMPO HA SIDO SALVADO",
                "GRACIAS A TU VALOR, CADA ERA CONTINUA SU CURSO.",
                "LA HISTORIA VUELVE A PERTENECER A TODOS.",
                3.0f,
                sf::Color(255, 224, 128)
            }
        };
    }
    else
    {
        scenes = {
            {
                SceneVisual::BadDefeat,
                "LA DERROTA",
                "UNA DESCARGA OSCURA DOBLEGA AL VIAJERO EN LA ARENA",
                "MIENTRAS ZAIFRACTUR RECLAMA LA SALA DEL TIEMPO.",
                3.4f,
                sf::Color(235, 78, 98)
            },
            {
                SceneVisual::BadCorruptedGem,
                "LA GEMA CORROMPIDA",
                "ZAIFRACTUR ARREBATA LOS FRAGMENTOS Y LOS TINE",
                "CON UN BRILLO CARMESI QUE QUIEBRA EL EQUILIBRIO.",
                3.4f,
                sf::Color(225, 65, 195)
            },
            {
                SceneVisual::BadZaifracturReigns,
                "EL DOMINIO DEL TIEMPO",
                "LOS RELOJES GIRAN AL REVES BAJO SU VOLUNTAD",
                "Y EL INNOMBRABLE SE ALZA COMO SENOR DE LOS SIGLOS.",
                3.4f,
                sf::Color(255, 70, 90)
            },
            {
                SceneVisual::BadErasCollapse,
                "CAOS EN LAS ERAS",
                "LAS FRONTERAS ENTRE EPOCAS SE DESGARRAN EN EL CIELO",
                "SUMIENDO AL PASADO, PRESENTE Y FUTURO EN EL CAOS.",
                3.4f,
                sf::Color(245, 72, 72)
            },
            {
                SceneVisual::BadInvasion,
                "LOS PELIGROS INVADEN",
                "BESTIAS PREHISTORICAS, SOLDADOS Y MAQUINAS DE GUERRA",
                "IRRUPEN JUNTOS SOBRE UNA CIUDAD SIN DEFENSA.",
                3.5f,
                sf::Color(255, 110, 82)
            },
            {
                SceneVisual::BadClosing,
                "EL TIEMPO LE PERTENECE",
                "LA OSCURIDAD CUBRE LAS ERAS... PERO OTRA LINEA",
                "TEMPORAL AUN PUEDE INTENTAR DETENERLO.",
                3.2f,
                sf::Color(235, 95, 110)
            }
        };
        scenes[4].line2 = "IRRUMPEN JUNTOS SOBRE UNA CIUDAD SIN DEFENSA.";
    }
}

void VideoIntroState::initializeMotes()
{
    motes.clear();
    motes.reserve(42);
    for (int i = 0; i < 42; ++i)
    {
        const float fi = static_cast<float>(i);
        motes.push_back({
            {
                std::fmod(fi * 0.173f + 0.04f, 1.f),
                std::fmod(fi * 0.289f + 0.09f, 1.f)
            },
            0.014f + static_cast<float>(i % 5) * 0.006f,
            fi * 1.17f,
            1.2f + static_cast<float>(i % 3) * 0.9f
        });
    }
}

std::size_t VideoIntroState::getTotalTextLength(const StoryScene& scene) const
{
    return scene.line1.size() + scene.line2.size();
}

bool VideoIntroState::isTextFullyRevealed() const
{
    if (currentSceneIndex >= scenes.size())
    {
        return true;
    }
    return static_cast<std::size_t>(revealChars) >=
           getTotalTextLength(scenes[currentSceneIndex]);
}

void VideoIntroState::requestSceneChange(std::size_t nextIndex)
{
    if (finishing || fadingOut || nextIndex >= scenes.size())
    {
        return;
    }

    pendingSceneIndex = nextIndex;
    fadingOut = true;
    fadingIn = false;
}

void VideoIntroState::advanceOrReveal()
{
    if (finishing || fadingOut || scenes.empty())
    {
        return;
    }

    if (!isTextFullyRevealed())
    {
        revealChars = static_cast<float>(
            getTotalTextLength(scenes[currentSceneIndex]));
        return;
    }

    if (currentSceneIndex + 1 >= scenes.size())
    {
        finishSequence();
        return;
    }

    requestSceneChange(currentSceneIndex + 1);
}

void VideoIntroState::goToPreviousScene()
{
    if (finishing || fadingOut || currentSceneIndex == 0)
    {
        return;
    }

    requestSceneChange(currentSceneIndex - 1);
}

void VideoIntroState::finishSequence()
{
    if (finishing || game == nullptr)
    {
        return;
    }

    finishing = true;
    const sf::Vector2u winSize = window->getSize();
    const Completion target = completion;
    game->startIrisTransition(
        {static_cast<float>(winSize.x) * 0.5f, static_cast<float>(winSize.y) * 0.5f},
        [g = game, target]()
        {
            if (target == Completion::Credits)
            {
                g->startCredits();
            }
            else
            {
                g->popState();
                g->startNewGame();
            }
        },
        0.55f,
        0.45f);
}

void VideoIntroState::handleEvent(sf::Event& event)
{
    if (finishing)
    {
        return;
    }

    if (const auto* keyReleased = event.getIf<sf::Event::KeyReleased>())
    {
        if (keyReleased->code == sf::Keyboard::Key::Enter)
        {
            ignoreEnterUntilRelease = false;
        }
        return;
    }

    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
    {
        if (keyPressed->code == sf::Keyboard::Key::Escape)
        {
            finishSequence();
            return;
        }

        if (keyPressed->code == sf::Keyboard::Key::Left)
        {
            goToPreviousScene();
            return;
        }

        if (keyPressed->code == sf::Keyboard::Key::Space ||
            keyPressed->code == sf::Keyboard::Key::Right ||
            (keyPressed->code == sf::Keyboard::Key::Enter &&
             !ignoreEnterUntilRelease))
        {
            advanceOrReveal();
            return;
        }
    }

    if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (mousePressed->button == sf::Mouse::Button::Left)
        {
            advanceOrReveal();
        }
    }
}

void VideoIntroState::update(float deltaTime)
{
    if (scenes.empty())
    {
        finishSequence();
        return;
    }

    const float dt = std::min(std::max(0.f, deltaTime), 0.05f);
    globalTime += dt;
    sceneTime += dt;

    for (StarMote& mote : motes)
    {
        mote.normalizedPos.y -= mote.riseSpeed * dt;
        if (mote.normalizedPos.y < -0.02f)
        {
            mote.normalizedPos.y = 1.02f;
        }
    }

    if (fadingOut)
    {
        fadeAlpha = std::min(255.f, fadeAlpha + FadeSpeed * dt);
        if (fadeAlpha >= 255.f)
        {
            currentSceneIndex = pendingSceneIndex;
            sceneTime = 0.f;
            revealChars = 0.f;
            fadingOut = false;
            fadingIn = true;
        }
        return;
    }

    if (fadingIn)
    {
        fadeAlpha = std::max(0.f, fadeAlpha - FadeSpeed * dt);
        if (fadeAlpha <= 0.f)
        {
            fadingIn = false;
        }
    }

    const StoryScene& scene = scenes[currentSceneIndex];
    const float totalChars = static_cast<float>(getTotalTextLength(scene));
    if (revealChars < totalChars)
    {
        revealChars = std::min(totalChars, revealChars + CharactersPerSecond * dt);
    }
    else if (!finishing)
    {
        const float typingDuration = totalChars / CharactersPerSecond;
        if (sceneTime >= typingDuration + scene.holdAfterTyping)
        {
            if (currentSceneIndex + 1 < scenes.size())
            {
                requestSceneChange(currentSceneIndex + 1);
            }
            else
            {
                finishSequence();
            }
        }
    }
}

void VideoIntroState::drawGradientRect(
    const sf::FloatRect& area,
    const sf::Color& topColor,
    const sf::Color& bottomColor)
{
    sf::VertexArray quad(sf::PrimitiveType::TriangleStrip, 4);
    quad[0].position = {area.position.x, area.position.y};
    quad[0].color = topColor;
    quad[1].position = {area.position.x + area.size.x, area.position.y};
    quad[1].color = topColor;
    quad[2].position = {area.position.x, area.position.y + area.size.y};
    quad[2].color = bottomColor;
    quad[3].position = {
        area.position.x + area.size.x,
        area.position.y + area.size.y
    };
    quad[3].color = bottomColor;
    window->draw(quad);
}

void VideoIntroState::drawPanningBackground(
    const TextureSlot& bg,
    const sf::Vector2f& viewSize,
    float startFraction,
    float panSpeed,
    const sf::Color& tint)
{
    if (!bg.loaded)
    {
        drawGradientRect(
            {{0.f, 0.f}, viewSize},
            sf::Color(12, 16, 36),
            sf::Color(8, 10, 20));
        return;
    }

    const sf::Vector2u texSize = bg.texture.getSize();
    if (texSize.x == 0 || texSize.y == 0)
    {
        return;
    }

    const float scale = viewSize.y / static_cast<float>(texSize.y);
    const float scaledW = static_cast<float>(texSize.x) * scale;
    const float maxScroll = std::max(0.f, scaledW - viewSize.x);
    const float offsetX = std::clamp(
        startFraction * maxScroll + panSpeed * sceneTime,
        0.f,
        maxScroll);

    sf::Sprite sprite(bg.texture);
    sprite.setScale({scale, scale});
    sprite.setPosition({-offsetX, 0.f});
    sprite.setColor(tint);
    window->draw(sprite);
}

void VideoIntroState::drawSplitEraPanels(
    const sf::Vector2f& viewSize,
    const TextureSlot& leftBg,
    const TextureSlot& centerBg,
    const TextureSlot& rightBg,
    const sf::Color& tint,
    bool corrupted)
{
    const TextureSlot* panels[3] = {&leftBg, &centerBg, &rightBg};
    const float startFractions[3] = {0.18f, 0.42f, 0.28f};
    const float panelW = viewSize.x / 3.f;

    for (int i = 0; i < 3; ++i)
    {
        const float left = static_cast<float>(i) * panelW;
        const TextureSlot& bg = *panels[i];

        if (bg.loaded && bg.texture.getSize().y > 0)
        {
            const sf::Vector2u texSize = bg.texture.getSize();
            const float scale = viewSize.y / static_cast<float>(texSize.y);
            const int srcW = std::min(
                static_cast<int>(texSize.x),
                std::max(1, static_cast<int>(std::ceil(panelW / scale))));
            const int maxSrcX = std::max(0, static_cast<int>(texSize.x) - srcW);
            const int drift = static_cast<int>(sceneTime * (corrupted ? 48.f : 22.f));
            const int srcX = std::clamp(
                static_cast<int>(startFractions[i] * static_cast<float>(maxSrcX)) + drift,
                0,
                maxSrcX);

            sf::Sprite panelSprite(bg.texture);
            panelSprite.setTextureRect(sf::IntRect(
                {srcX, 0},
                {srcW, static_cast<int>(texSize.y)}));
            panelSprite.setScale({scale, scale});
            panelSprite.setPosition({left, 0.f});
            panelSprite.setColor(tint);
            window->draw(panelSprite);
        }
        else
        {
            drawGradientRect(
                {{left, 0.f}, {panelW, viewSize.y}},
                sf::Color(16, 14, 30),
                sf::Color(8, 8, 16));
        }

        if (i > 0)
        {
            sf::RectangleShape divider({3.f, viewSize.y});
            divider.setPosition({left - 1.5f, 0.f});
            divider.setFillColor(corrupted
                ? sf::Color(245, 70, 95, 215)
                : sf::Color(235, 200, 120, 195));
            window->draw(divider);
        }
    }
}

void VideoIntroState::drawAnimatedSprite(
    const TextureSlot& slot,
    int frameWidth,
    int frameHeight,
    int frameCount,
    float frameDuration,
    float animTime,
    bool loop,
    const sf::Vector2f& feetPos,
    float scale,
    bool facingRight,
    bool drawShadow,
    const sf::Color& tint)
{
    if (!slot.loaded || frameWidth <= 0 || frameHeight <= 0 || frameCount <= 0)
    {
        return;
    }

    if (drawShadow)
    {
        const float rx = static_cast<float>(frameWidth) * scale * 0.28f;
        sf::CircleShape shadow(rx, 24);
        shadow.setOrigin({rx, rx});
        shadow.setScale({1.f, 0.28f});
        shadow.setPosition({feetPos.x, feetPos.y - 2.f});
        shadow.setFillColor(sf::Color(0, 0, 0, 130));
        window->draw(shadow);
    }

    int frame = 0;
    if (frameCount > 1 && frameDuration > 0.f)
    {
        const int raw = std::max(0, static_cast<int>(animTime / frameDuration));
        frame = loop ? (raw % frameCount) : std::min(frameCount - 1, raw);
    }

    const int maxFramesInTex =
        std::max(1, static_cast<int>(slot.texture.getSize().x) / frameWidth);
    frame = std::clamp(frame, 0, maxFramesInTex - 1);

    sf::Sprite sprite(slot.texture);
    sprite.setTextureRect(sf::IntRect(
        {frame * frameWidth, 0},
        {frameWidth, frameHeight}));
    sprite.setOrigin({
        static_cast<float>(frameWidth) * 0.5f,
        static_cast<float>(frameHeight)
    });
    sprite.setScale({facingRight ? scale : -scale, scale});
    sprite.setPosition(feetPos);
    sprite.setColor(tint);
    window->draw(sprite);
}

void VideoIntroState::drawEnergyBeam(
    const sf::Vector2f& start,
    const sf::Vector2f& end,
    float outerWidth,
    const sf::Color& outerColor,
    const sf::Color& coreColor,
    float flicker)
{
    const sf::Vector2f diff = end - start;
    const float len = std::hypot(diff.x, diff.y);
    if (len <= 1.f)
    {
        return;
    }

    const float ang = std::atan2(diff.y, diff.x) * 180.f / Pi;
    const float currentW = outerWidth * (0.85f + 0.30f * flicker);

    sf::RectangleShape outer({len, currentW});
    outer.setOrigin({0.f, currentW * 0.5f});
    outer.setPosition(start);
    outer.setRotation(sf::degrees(ang));
    outer.setFillColor(sf::Color(
        outerColor.r,
        outerColor.g,
        outerColor.b,
        clampAlpha(static_cast<float>(outerColor.a) * (0.70f + 0.30f * flicker))));
    window->draw(outer);

    const float coreW = std::max(3.f, currentW * 0.34f);
    sf::RectangleShape core({len, coreW});
    core.setOrigin({0.f, coreW * 0.5f});
    core.setPosition(start);
    core.setRotation(sf::degrees(ang));
    core.setFillColor(sf::Color(
        coreColor.r,
        coreColor.g,
        coreColor.b,
        clampAlpha(static_cast<float>(coreColor.a) * (0.80f + 0.20f * flicker))));
    window->draw(core);
}

void VideoIntroState::drawClockworkRing(
    const sf::Vector2f& center,
    float radius,
    float angleDeg,
    const sf::Color& color,
    int ticks)
{
    sf::CircleShape ring(radius, 64);
    ring.setOrigin({radius, radius});
    ring.setPosition(center);
    ring.setFillColor(sf::Color::Transparent);
    ring.setOutlineThickness(std::max(1.8f, radius * 0.016f));
    ring.setOutlineColor(color);
    window->draw(ring);

    const float innerR = radius * 0.88f;
    sf::CircleShape inner(innerR, 56);
    inner.setOrigin({innerR, innerR});
    inner.setPosition(center);
    inner.setFillColor(sf::Color::Transparent);
    inner.setOutlineThickness(1.2f);
    inner.setOutlineColor(sf::Color(color.r, color.g, color.b, clampAlpha(color.a * 0.55f)));
    window->draw(inner);

    for (int i = 0; i < ticks; ++i)
    {
        const float deg = angleDeg + static_cast<float>(i) * (360.f / static_cast<float>(ticks));
        const float rad = deg * Pi / 180.f;
        const bool major = (i % 3 == 0);
        const float len = major ? radius * 0.13f : radius * 0.07f;
        const float thick = major ? std::max(2.5f, radius * 0.02f) : 1.5f;

        sf::RectangleShape tick({thick, len});
        tick.setOrigin({thick * 0.5f, len * 0.5f});
        tick.setPosition({
            center.x + std::cos(rad) * (radius * 0.94f),
            center.y + std::sin(rad) * (radius * 0.94f)
        });
        tick.setRotation(sf::degrees(deg + 90.f));
        tick.setFillColor(color);
        window->draw(tick);
    }
}

void VideoIntroState::drawCrystalGem(
    const sf::Vector2f& center,
    float size,
    const sf::Color& coreColor,
    const sf::Color& glowColor,
    float pulse,
    bool corrupted)
{
    for (int r = 3; r >= 1; --r)
    {
        const float rad = size * (0.95f + static_cast<float>(r) * 0.55f) * (1.f + 0.06f * pulse);
        sf::CircleShape aura(rad, 40);
        aura.setOrigin({rad, rad});
        aura.setPosition(center);
        aura.setFillColor(sf::Color(
            glowColor.r,
            glowColor.g,
            glowColor.b,
            clampAlpha(72.f / static_cast<float>(r))));
        window->draw(aura);
    }

    for (int i = 0; i < 8; ++i)
    {
        const float deg = globalTime * (corrupted ? -32.f : 24.f) + static_cast<float>(i) * 45.f;
        const float len = size * (2.5f + 0.45f * std::sin(globalTime * 4.f + static_cast<float>(i)));
        sf::RectangleShape ray({size * 0.12f, len});
        ray.setOrigin({size * 0.06f, len * 0.5f});
        ray.setPosition(center);
        ray.setRotation(sf::degrees(deg));
        ray.setFillColor(sf::Color(glowColor.r, glowColor.g, glowColor.b, 58));
        window->draw(ray);
    }

    sf::ConvexShape gem(6);
    gem.setPoint(0, {0.f, -size});
    gem.setPoint(1, {size * 0.68f, -size * 0.28f});
    gem.setPoint(2, {size * 0.56f, size * 0.45f});
    gem.setPoint(3, {0.f, size});
    gem.setPoint(4, {-size * 0.56f, size * 0.45f});
    gem.setPoint(5, {-size * 0.68f, -size * 0.28f});
    gem.setPosition(center);
    gem.setFillColor(coreColor);
    gem.setOutlineThickness(3.f);
    gem.setOutlineColor(sf::Color(245, 250, 255, 235));
    window->draw(gem);

    sf::ConvexShape facet(4);
    facet.setPoint(0, {0.f, -size * 0.78f});
    facet.setPoint(1, {size * 0.34f, -size * 0.14f});
    facet.setPoint(2, {0.f, size * 0.62f});
    facet.setPoint(3, {-size * 0.22f, -size * 0.10f});
    facet.setPosition(center);
    facet.setFillColor(sf::Color(255, 255, 255, corrupted ? 65 : 135));
    window->draw(facet);
}

void VideoIntroState::drawGemShard(
    const sf::Vector2f& center,
    float size,
    float rotationDeg,
    const sf::Color& color)
{
    sf::CircleShape glow(size * 1.45f, 24);
    glow.setOrigin({size * 1.45f, size * 1.45f});
    glow.setPosition(center);
    glow.setFillColor(sf::Color(color.r, color.g, color.b, 75));
    window->draw(glow);

    sf::ConvexShape shard(5);
    shard.setPoint(0, {0.f, -size});
    shard.setPoint(1, {size * 0.58f, -size * 0.12f});
    shard.setPoint(2, {size * 0.30f, size * 0.85f});
    shard.setPoint(3, {-size * 0.34f, size * 0.60f});
    shard.setPoint(4, {-size * 0.54f, -size * 0.22f});
    shard.setPosition(center);
    shard.setRotation(sf::degrees(rotationDeg));
    shard.setFillColor(color);
    shard.setOutlineThickness(2.f);
    shard.setOutlineColor(sf::Color(250, 252, 255, 235));
    window->draw(shard);
}

void VideoIntroState::drawPortalVortex(
    const sf::Vector2f& center,
    float radius,
    const sf::Color& outerColor,
    const sf::Color& innerColor,
    float time)
{
    for (int layer = 4; layer >= 1; --layer)
    {
        const float factor = 0.55f + static_cast<float>(layer) * 0.25f;
        const float r = radius * factor * (1.f + 0.04f * std::sin(time * 5.f + static_cast<float>(layer)));
        sf::CircleShape oval(r, 48);
        oval.setOrigin({r, r});
        oval.setScale({0.68f, 1.32f});
        oval.setPosition(center);
        oval.setFillColor(sf::Color(
            outerColor.r,
            outerColor.g,
            outerColor.b,
            clampAlpha(195.f / static_cast<float>(layer))));
        window->draw(oval);
    }

    const float coreR = radius * 0.62f;
    sf::CircleShape core(coreR, 40);
    core.setOrigin({coreR, coreR});
    core.setScale({0.64f, 1.26f});
    core.setPosition(center);
    core.setFillColor(innerColor);
    window->draw(core);

    for (int i = 0; i < 10; ++i)
    {
        const float a = time * 2.8f + static_cast<float>(i) * (2.f * Pi / 10.f);
        const float dist = radius * (0.85f + 0.35f * std::sin(time * 3.f + static_cast<float>(i)));
        sf::CircleShape spark(3.5f);
        spark.setOrigin({3.5f, 3.5f});
        spark.setPosition({
            center.x + std::cos(a) * dist * 0.72f,
            center.y + std::sin(a) * dist * 1.25f
        });
        spark.setFillColor(sf::Color(255, 255, 255, 225));
        window->draw(spark);
    }
}

void VideoIntroState::drawSceneArtwork(
    const StoryScene& scene,
    const sf::Vector2f& viewSize)
{
    const sf::Vector2f center{viewSize.x * 0.5f, viewSize.y * 0.5f};
    const float unit = std::min(viewSize.x / 1280.f, viewSize.y / 640.f);
    const float groundY = viewSize.y * 0.89f;
    const float heroScale = std::max(2.2f, 3.4f * unit);
    const float bossScale = std::max(2.8f, 4.4f * unit);
    const float enemyScale = std::max(2.0f, 3.1f * unit);
    const float pulse = 0.5f + 0.5f * std::sin(globalTime * 3.6f);
    const float flicker = 0.5f + 0.5f * std::sin(globalTime * 28.f);

    switch (scene.visual)
    {
        // ==================== INTRODUCCION ====================
        case SceneVisual::GemSanctuary:
        {
            drawPanningBackground(bgHallOfTime, viewSize, 0.12f, 22.f, sf::Color(155, 180, 225));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(8, 14, 34, 105),
                sf::Color(10, 10, 24, 125));

            drawClockworkRing(center, 215.f * unit, globalTime * 10.f, sf::Color(235, 198, 115, 110), 12);
            drawClockworkRing(center, 150.f * unit, -globalTime * 18.f, sf::Color(120, 220, 255, 125), 12);

            drawCrystalGem(
                {center.x, center.y - 12.f * unit + std::sin(globalTime * 2.4f) * 9.f * unit},
                72.f * unit,
                sf::Color(165, 242, 255),
                sf::Color(110, 225, 255),
                pulse,
                false);
            break;
        }

        case SceneVisual::ZaifracturAppears:
        {
            drawPanningBackground(bgHallOfTime, viewSize, 0.35f, -18.f, sf::Color(145, 85, 165));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(28, 8, 36, 120),
                sf::Color(10, 5, 18, 145));

            drawClockworkRing(
                {center.x + 150.f * unit, center.y - 20.f * unit},
                185.f * unit, -globalTime * 24.f, sf::Color(225, 70, 175, 115), 12);

            drawCrystalGem(
                {center.x - 240.f * unit, center.y - 10.f * unit},
                54.f * unit,
                sf::Color(165, 240, 255),
                sf::Color(115, 225, 255),
                pulse,
                false);

            const float walkIn = std::clamp(sceneTime / 1.4f, 0.f, 1.f);
            const float bossX = center.x + (380.f - walkIn * 210.f) * unit;
            const bool attacking = walkIn >= 1.f;

            const float auraR = 115.f * unit * (1.f + 0.08f * pulse);
            sf::CircleShape aura(auraR, 36);
            aura.setOrigin({auraR, auraR});
            aura.setPosition({bossX, groundY - 125.f * unit});
            aura.setFillColor(sf::Color(220, 45, 175, 65));
            window->draw(aura);

            drawAnimatedSprite(
                attacking ? bossAttack : bossWalk,
                64, 64, 5, 0.12f,
                sceneTime, true,
                {bossX, groundY},
                bossScale,
                false);

            if (attacking)
            {
                drawEnergyBeam(
                    {bossX - 75.f * unit, groundY - 140.f * unit},
                    {center.x - 240.f * unit, center.y - 10.f * unit},
                    18.f * unit,
                    sf::Color(235, 85, 255, 185),
                    sf::Color(255, 240, 255, 235),
                    flicker);
            }
            break;
        }

        case SceneVisual::GemShatters:
        {
            drawSplitEraPanels(
                viewSize, bgMedieval, bgNightCity, bgFuture,
                sf::Color(185, 185, 200), false);
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(8, 10, 22, 95),
                sf::Color(8, 8, 18, 125));

            const float panelW = viewSize.x / 3.f;
            const float burst = std::clamp(sceneTime / 1.8f, 0.f, 1.f);
            const float eased = 1.f - std::pow(1.f - burst, 3.f);

            drawAnimatedSprite(
                enemyKnight, 64, 64, 5, 0.13f, sceneTime, true,
                {panelW * 0.5f, groundY}, enemyScale, true);
            drawAnimatedSprite(
                enemyAlien, 64, 64, 5, 0.13f, sceneTime, true,
                {panelW * 1.5f, groundY}, enemyScale, false);
            drawAnimatedSprite(
                enemyRobot, 64, 64, 5, 0.13f, sceneTime, true,
                {panelW * 2.5f, groundY}, enemyScale, false);

            const sf::Color shardColors[3] = {
                sf::Color(185, 115, 255),
                sf::Color(255, 210, 95),
                sf::Color(95, 235, 255)
            };
            for (int i = 0; i < 3; ++i)
            {
                const float x = panelW * (static_cast<float>(i) + 0.5f);
                const float y = (-40.f + eased * (viewSize.y * 0.36f + 40.f)) +
                                std::sin(globalTime * 3.5f + static_cast<float>(i)) * 8.f * unit;
                drawGemShard(
                    {x, y},
                    30.f * unit,
                    globalTime * 48.f * (i == 1 ? -1.f : 1.f),
                    shardColors[i]);
            }
            break;
        }

        case SceneVisual::TimeRift:
        {
            drawPanningBackground(bgNightCity, viewSize, 0.10f, 34.f, sf::Color(180, 195, 225));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(8, 12, 28, 70),
                sf::Color(8, 10, 22, 110));

            const sf::Vector2f riftCenter{center.x + 260.f * unit, groundY - 120.f * unit};
            drawPortalVortex(
                riftCenter,
                115.f * unit,
                sf::Color(85, 215, 255),
                sf::Color(240, 252, 255),
                globalTime);

            const float walkProgress = std::clamp(sceneTime / 3.8f, 0.f, 1.f);
            const float heroX = center.x - (340.f - walkProgress * 390.f) * unit;
            drawAnimatedSprite(
                heroWalk, 64, 64, 4, 0.13f, sceneTime, true,
                {heroX, groundY}, heroScale, true);
            break;
        }

        case SceneVisual::DarkNexus:
        {
            drawPanningBackground(bgHallOfTime, viewSize, 0.52f, 14.f, sf::Color(115, 120, 155));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(6, 8, 20, 130),
                sf::Color(8, 8, 22, 145));

            const sf::Color eraColors[3] = {
                sf::Color(175, 110, 255),
                sf::Color(255, 205, 95),
                sf::Color(95, 235, 255)
            };
            const float xs[3] = {-320.f, 0.f, 320.f};
            for (int i = 0; i < 3; ++i)
            {
                drawPortalVortex(
                    {center.x + xs[i] * unit, groundY - 155.f * unit},
                    (i == 1 ? 74.f : 60.f) * unit,
                    eraColors[i],
                    sf::Color(18, 16, 32),
                    globalTime + static_cast<float>(i) * 1.4f);
            }

            const float beamW = (76.f + 16.f * pulse) * unit;
            sf::RectangleShape lightBeam({beamW, viewSize.y});
            lightBeam.setOrigin({beamW * 0.5f, 0.f});
            lightBeam.setPosition({center.x, 0.f});
            lightBeam.setFillColor(sf::Color(255, 224, 130, 42));
            window->draw(lightBeam);

            drawAnimatedSprite(
                heroWalk, 64, 64, 1, 0.15f, sceneTime, true,
                {center.x, groundY}, heroScale * 1.05f, true);
            break;
        }

        case SceneVisual::HallOfTime:
        {
            drawPanningBackground(bgHallOfTime, viewSize, 0.65f, -20.f, sf::Color(150, 95, 130));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(26, 8, 24, 105),
                sf::Color(12, 6, 18, 135));

            drawClockworkRing(
                {center.x - 290.f * unit, center.y - 30.f * unit},
                145.f * unit, -globalTime * 18.f, sf::Color(225, 175, 85, 95), 12);
            drawClockworkRing(
                {center.x + 290.f * unit, center.y + 10.f * unit},
                160.f * unit, globalTime * 14.f, sf::Color(225, 175, 85, 95), 12);
            drawClockworkRing(
                center, 215.f * unit, -globalTime * 11.f, sf::Color(235, 70, 110, 120), 12);

            const float hoverY = std::sin(globalTime * 2.8f) * 12.f * unit;
            drawAnimatedSprite(
                bossJump, 64, 64, 6, 0.12f, sceneTime, true,
                {center.x, groundY - 24.f * unit + hoverY},
                bossScale * 1.1f, false);
            break;
        }

        case SceneVisual::TitleCard:
        {
            drawPanningBackground(bgHallOfTime, viewSize, 0.25f, 16.f, sf::Color(125, 135, 175));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(8, 10, 24, 135),
                sf::Color(10, 8, 20, 155));

            drawClockworkRing(center, 245.f * unit, globalTime * 8.f, sf::Color(245, 205, 110, 100), 12);
            drawClockworkRing(center, 185.f * unit, -globalTime * 13.f, sf::Color(125, 220, 255, 95), 12);

            drawAnimatedSprite(
                heroAttack, 64, 64, 5, 0.14f, sceneTime, true,
                {center.x - 310.f * unit, groundY}, heroScale * 1.1f, true);
            drawAnimatedSprite(
                bossAttack, 64, 64, 5, 0.14f, sceneTime, true,
                {center.x + 310.f * unit, groundY}, bossScale * 1.05f, false);

            drawPixelText(
                "CHRONOCRAT",
                {center.x, center.y - 45.f * unit},
                std::clamp(8.2f * unit, 4.5f, 9.2f),
                sf::Color(255, 226, 132));
            break;
        }

        // ==================== FINAL BUENO ====================
        case SceneVisual::GoodFinalDuel:
        {
            drawPanningBackground(bgHallOfTime, viewSize, 0.30f, 18.f, sf::Color(175, 175, 220));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(14, 16, 40, 95),
                sf::Color(10, 10, 26, 125));

            drawClockworkRing(center, 230.f * unit, globalTime * 22.f, sf::Color(240, 205, 120, 95), 12);

            const sf::Vector2f heroPos{center.x - 300.f * unit, groundY};
            const sf::Vector2f bossPos{center.x + 300.f * unit, groundY};
            const float clashShift = std::sin(globalTime * 7.5f) * 24.f * unit +
                                     std::clamp(sceneTime * 16.f, 0.f, 58.f) * unit;
            const sf::Vector2f clashPoint{center.x + clashShift, groundY - 122.f * unit};

            // Choque de rayos: energia dorada/cian del heroe vs energia purpura de Zaifractur
            drawEnergyBeam(
                {heroPos.x + 58.f * unit, groundY - 112.f * unit},
                clashPoint,
                22.f * unit,
                sf::Color(115, 232, 255, 210),
                sf::Color(255, 250, 220, 245),
                flicker);
            drawEnergyBeam(
                {bossPos.x - 70.f * unit, groundY - 134.f * unit},
                clashPoint,
                22.f * unit,
                sf::Color(225, 65, 240, 210),
                sf::Color(255, 220, 255, 240),
                1.f - flicker);

            // Nucleo de choque con chispas
            const float clashR = (42.f + 12.f * flicker) * unit;
            sf::CircleShape clashOuter(clashR * 1.45f, 32);
            clashOuter.setOrigin({clashR * 1.45f, clashR * 1.45f});
            clashOuter.setPosition(clashPoint);
            clashOuter.setFillColor(sf::Color(255, 235, 165, 105));
            window->draw(clashOuter);

            sf::CircleShape clashCore(clashR * 0.72f, 28);
            clashCore.setOrigin({clashR * 0.72f, clashR * 0.72f});
            clashCore.setPosition(clashPoint);
            clashCore.setFillColor(sf::Color(255, 255, 255, 245));
            window->draw(clashCore);

            for (int i = 0; i < 8; ++i)
            {
                const float a = globalTime * 6.f + static_cast<float>(i) * (Pi * 0.25f);
                const float r = (52.f + 22.f * std::sin(globalTime * 11.f + static_cast<float>(i))) * unit;
                sf::CircleShape sp(4.f * unit);
                sp.setOrigin({4.f * unit, 4.f * unit});
                sp.setPosition({clashPoint.x + std::cos(a) * r, clashPoint.y + std::sin(a) * r});
                sp.setFillColor(i % 2 == 0 ? sf::Color(145, 240, 255) : sf::Color(255, 215, 110));
                window->draw(sp);
            }

            drawAnimatedSprite(
                heroFire.loaded ? heroFire : heroAttack,
                64, 64, 5, 0.11f, sceneTime, true,
                heroPos, heroScale * 1.08f, true);
            drawAnimatedSprite(
                bossAttack, 64, 64, 5, 0.11f, sceneTime, true,
                bossPos, bossScale, false);
            break;
        }

        case SceneVisual::GoodFinalBlow:
        {
            drawPanningBackground(bgHallOfTime, viewSize, 0.42f, 12.f, sf::Color(220, 215, 240));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(24, 28, 52, 75),
                sf::Color(12, 12, 26, 105));

            const float lunge = std::clamp(sceneTime / 0.55f, 0.f, 1.f);
            const float easedLunge = 1.f - std::pow(1.f - lunge, 3.f);
            const float impactTime = std::max(0.f, sceneTime - 0.50f);
            const float impactProgress = std::clamp(impactTime / 1.4f, 0.f, 1.f);

            const float heroX = center.x - (270.f - easedLunge * 175.f) * unit;
            const float bossX = center.x + (145.f + impactProgress * 70.f) * unit;

            // Onda expansiva luminosa al impactar
            if (impactTime > 0.f)
            {
                const float waveR = (45.f + impactProgress * 310.f) * unit;
                sf::CircleShape ring(waveR, 48);
                ring.setOrigin({waveR, waveR});
                ring.setPosition({bossX - 20.f * unit, groundY - 120.f * unit});
                ring.setFillColor(sf::Color(
                    255, 244, 195, clampAlpha((1.f - impactProgress) * 145.f)));
                ring.setOutlineThickness(5.f * unit);
                ring.setOutlineColor(sf::Color(
                    255, 255, 255, clampAlpha((1.f - impactProgress) * 235.f)));
                window->draw(ring);
            }

            drawAnimatedSprite(
                heroFire.loaded ? heroFire : heroAttack,
                64, 64, 5, 0.10f, sceneTime, false,
                {heroX, groundY}, heroScale * 1.12f, true);

            const float bossAlpha = impactTime > 0.9f
                ? std::clamp(1.f - (impactTime - 0.9f) / 2.2f, 0.25f, 1.f)
                : 1.f;
            drawAnimatedSprite(
                impactTime > 0.f ? bossDie : bossAttack,
                64, 64, 5, 0.20f, impactTime, false,
                {bossX, groundY}, bossScale, false, true,
                sf::Color(255, 255, 255, clampAlpha(bossAlpha * 255.f)));

            // Destello breve en el instante exacto del impacto
            if (impactTime > 0.f && impactTime < 0.35f)
            {
                const float flashA = (1.f - impactTime / 0.35f) * 195.f;
                sf::RectangleShape flash(viewSize);
                flash.setFillColor(sf::Color(255, 252, 235, clampAlpha(flashA)));
                window->draw(flash);
            }
            break;
        }

        case SceneVisual::GoodGemReunited:
        {
            drawPanningBackground(bgHallOfTime, viewSize, 0.22f, 18.f, sf::Color(200, 222, 255));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(12, 22, 46, 85),
                sf::Color(10, 14, 28, 110));

            const sf::Vector2f gemCenter{center.x, center.y - 68.f * unit};
            const float mergeT = std::clamp(sceneTime / 1.85f, 0.f, 1.f);

            drawClockworkRing(
                gemCenter, 205.f * unit, globalTime * 15.f,
                sf::Color(255, 222, 130, 130), 12);

            if (mergeT < 1.f)
            {
                const float eased = mergeT * mergeT;
                const float orbitR = (1.f - eased) * 185.f * unit;
                const float spin = mergeT * mergeT * 12.f;
                const sf::Color shardColors[3] = {
                    sf::Color(185, 115, 255),
                    sf::Color(255, 210, 95),
                    sf::Color(95, 235, 255)
                };

                for (int i = 0; i < 3; ++i)
                {
                    const float a = spin + static_cast<float>(i) * (2.f * Pi / 3.f);
                    drawGemShard(
                        {
                            gemCenter.x + std::cos(a) * orbitR,
                            gemCenter.y + std::sin(a) * orbitR * 0.65f
                        },
                        30.f * unit,
                        a * 55.f,
                        shardColors[i]);
                }
            }
            else
            {
                drawCrystalGem(
                    gemCenter,
                    74.f * unit,
                    sf::Color(245, 252, 255),
                    sf::Color(135, 235, 255),
                    pulse,
                    false);
            }

            drawAnimatedSprite(
                heroWalk, 64, 64, 1, 0.15f, sceneTime, true,
                {center.x, groundY}, heroScale * 1.05f, true);
            break;
        }

        case SceneVisual::GoodErasRestored:
        {
            drawSplitEraPanels(
                viewSize, bgPrehistory, bgDayCity, bgFuture,
                sf::Color(235, 238, 248), false);
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(255, 235, 175, 38),
                sf::Color(12, 18, 34, 65));

            const float panelW = viewSize.x / 3.f;
            const sf::Color eraGlows[3] = {
                sf::Color(200, 155, 255, 155),
                sf::Color(255, 224, 130, 165),
                sf::Color(125, 235, 255, 155)
            };
            for (int i = 0; i < 3; ++i)
            {
                drawClockworkRing(
                    {panelW * (static_cast<float>(i) + 0.5f), viewSize.y * 0.44f},
                    108.f * unit,
                    globalTime * (12.f + static_cast<float>(i) * 4.f),
                    eraGlows[i],
                    12);
            }
            break;
        }

        case SceneVisual::GoodPortalHome:
        {
            drawPanningBackground(bgDayCity, viewSize, 0.18f, 24.f, sf::Color(250, 246, 236));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(255, 236, 185, 32),
                sf::Color(14, 18, 30, 60));

            const sf::Vector2f portalPos{center.x - 240.f * unit, groundY - 122.f * unit};
            drawPortalVortex(
                portalPos,
                118.f * unit,
                sf::Color(255, 232, 165),
                sf::Color(255, 255, 255),
                globalTime);

            // El heroe sale del portal hacia el centro de su ciudad en paz
            const float walk = std::clamp(sceneTime / 3.0f, 0.f, 1.f);
            const float heroX = center.x - (210.f - walk * 270.f) * unit;
            drawAnimatedSprite(
                heroWalk, 64, 64, walk < 1.f ? 4 : 1, 0.13f, sceneTime, true,
                {heroX, groundY}, heroScale * 1.05f, true);
            break;
        }

        case SceneVisual::GoodClosing:
        {
            drawPanningBackground(bgHallOfTime, viewSize, 0.50f, 14.f, sf::Color(185, 200, 235));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(10, 14, 30, 120),
                sf::Color(12, 12, 24, 145));

            drawClockworkRing(center, 235.f * unit, globalTime * 8.f, sf::Color(255, 224, 128, 120), 12);
            drawCrystalGem(
                {center.x, center.y - 95.f * unit},
                52.f * unit,
                sf::Color(245, 252, 255),
                sf::Color(255, 224, 135),
                pulse,
                false);

            drawPixelText(
                "EQUILIBRIO RESTAURADO",
                {center.x, center.y + 38.f * unit},
                std::clamp(5.2f * unit, 3.0f, 6.0f),
                sf::Color(255, 232, 150));
            break;
        }

        // ==================== FINAL MALO ====================
        case SceneVisual::BadDefeat:
        {
            drawPanningBackground(bgHallOfTime, viewSize, 0.45f, -12.f, sf::Color(145, 68, 86));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(30, 6, 18, 115),
                sf::Color(10, 4, 12, 150));

            const float heroX = center.x - 195.f * unit;
            const float bossX = center.x + 195.f * unit;
            const bool firing = sceneTime < 0.85f;

            if (firing)
            {
                drawEnergyBeam(
                    {bossX - 75.f * unit, groundY - 138.f * unit},
                    {heroX + 18.f * unit, groundY - 92.f * unit},
                    24.f * unit,
                    sf::Color(235, 40, 85, 225),
                    sf::Color(255, 210, 225, 245),
                    flicker);
            }

            drawAnimatedSprite(
                heroDie, 64, 64, 5, 0.22f, sceneTime, false,
                {heroX, groundY}, heroScale * 1.08f, true);
            drawAnimatedSprite(
                firing ? bossAttack : bossWalk,
                64, 64, 5, 0.14f, sceneTime, true,
                {bossX - std::clamp(sceneTime - 0.85f, 0.f, 1.8f) * 32.f * unit, groundY},
                bossScale * 1.05f, false);
            break;
        }

        case SceneVisual::BadCorruptedGem:
        {
            drawPanningBackground(bgHallOfTime, viewSize, 0.58f, -16.f, sf::Color(135, 52, 95));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(34, 6, 24, 125),
                sf::Color(12, 4, 16, 155));

            const sf::Vector2f gemCenter{center.x, center.y - 72.f * unit};
            const float corruptT = std::clamp(sceneTime / 1.7f, 0.f, 1.f);

            drawClockworkRing(
                gemCenter, 210.f * unit, -globalTime * 26.f,
                sf::Color(225, 45, 95, 130), 12);

            if (corruptT < 1.f)
            {
                const float r = (1.f - corruptT * corruptT) * 185.f * unit;
                const float spin = -corruptT * corruptT * 11.f;
                for (int i = 0; i < 3; ++i)
                {
                    const float a = spin + static_cast<float>(i) * (2.f * Pi / 3.f);
                    drawGemShard(
                        {gemCenter.x + std::cos(a) * r, gemCenter.y + std::sin(a) * r * 0.65f},
                        30.f * unit,
                        -a * 55.f,
                        sf::Color(235, 45, 110));
                }
            }
            else
            {
                drawCrystalGem(
                    gemCenter,
                    72.f * unit,
                    sf::Color(215, 34, 115),
                    sf::Color(255, 45, 85),
                    pulse,
                    true);
            }

            drawAnimatedSprite(
                bossAttack, 64, 64, 5, 0.13f, sceneTime, true,
                {center.x, groundY}, bossScale * 1.04f, false);
            break;
        }

        case SceneVisual::BadZaifracturReigns:
        {
            drawPanningBackground(bgHallOfTime, viewSize, 0.68f, -24.f, sf::Color(145, 45, 72));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(34, 5, 16, 125),
                sf::Color(10, 3, 10, 155));

            // Relojes rotos girando en sentido inverso
            drawClockworkRing(
                {center.x - 310.f * unit, center.y - 35.f * unit},
                155.f * unit, -globalTime * 28.f, sf::Color(235, 55, 85, 115), 12);
            drawClockworkRing(
                {center.x + 310.f * unit, center.y + 15.f * unit},
                170.f * unit, -globalTime * 22.f, sf::Color(210, 45, 145, 115), 12);
            drawClockworkRing(
                center, 225.f * unit, -globalTime * 16.f, sf::Color(255, 65, 95, 130), 12);

            // Relampagos carmesi a los lados
            for (int side : {-1, 1})
            {
                const float flash = std::max(
                    0.f,
                    std::sin(globalTime * 6.5f + static_cast<float>(side) * 1.8f));
                if (flash > 0.55f)
                {
                    drawEnergyBeam(
                        {center.x + static_cast<float>(side) * 340.f * unit, 0.f},
                        {center.x + static_cast<float>(side) * 260.f * unit, groundY},
                        16.f * unit,
                        sf::Color(255, 50, 95, clampAlpha((flash - 0.55f) * 480.f)),
                        sf::Color(255, 225, 235, clampAlpha((flash - 0.55f) * 520.f)),
                        flicker);
                }
            }

            const float hoverY = std::sin(globalTime * 3.0f) * 14.f * unit;
            drawAnimatedSprite(
                bossJump, 64, 64, 6, 0.11f, sceneTime, true,
                {center.x, groundY - 36.f * unit + hoverY},
                bossScale * 1.15f, false);
            break;
        }

        case SceneVisual::BadErasCollapse:
        {
            drawSplitEraPanels(
                viewSize, bgMedieval, bgNightCity, bgFuture,
                sf::Color(165, 76, 92), true);
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(34, 6, 18, 105),
                sf::Color(12, 4, 12, 135));

            const float panelW = viewSize.x / 3.f;
            for (int i = 0; i < 3; ++i)
            {
                drawPortalVortex(
                    {panelW * (static_cast<float>(i) + 0.5f), viewSize.y * 0.34f},
                    66.f * unit,
                    sf::Color(230, 40, 75),
                    sf::Color(24, 6, 20),
                    -globalTime * 1.6f + static_cast<float>(i));
            }

            drawAnimatedSprite(
                enemyKnight, 64, 64, 5, 0.11f, sceneTime, true,
                {panelW * 0.5f, groundY}, enemyScale, true);
            drawAnimatedSprite(
                enemyAlien, 64, 64, 5, 0.11f, sceneTime, true,
                {panelW * 1.5f, groundY}, enemyScale, false);
            drawAnimatedSprite(
                enemyRobot, 64, 64, 5, 0.11f, sceneTime, true,
                {panelW * 2.5f, groundY}, enemyScale, false);
            break;
        }

        case SceneVisual::BadInvasion:
        {
            drawPanningBackground(bgNightCity, viewSize, 0.25f, 38.f, sf::Color(175, 86, 96));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(38, 8, 18, 95),
                sf::Color(14, 4, 12, 125));

            // Grietas temporales abiertas en el cielo nocturno
            drawPortalVortex(
                {center.x - 270.f * unit, viewSize.y * 0.26f},
                62.f * unit, sf::Color(235, 50, 85), sf::Color(22, 6, 18), -globalTime * 1.5f);
            drawPortalVortex(
                {center.x + 270.f * unit, viewSize.y * 0.24f},
                62.f * unit, sf::Color(215, 55, 175), sf::Color(22, 6, 18), -globalTime * 1.8f);

            const float march = std::min(sceneTime * 42.f, 180.f) * unit;

            // Dinosaurio prehistorico (128x96, 5 frames)
            drawAnimatedSprite(
                enemyDino, 128, 96, 5, 0.12f, sceneTime, true,
                {center.x - 360.f * unit + march * 0.85f, groundY},
                enemyScale * 0.82f, true);

            // Caballero medieval
            drawAnimatedSprite(
                enemyKnight, 64, 64, 5, 0.11f, sceneTime, true,
                {center.x - 110.f * unit + march, groundY + 6.f * unit},
                enemyScale, true);

            // Extraterrestre del presente
            drawAnimatedSprite(
                enemyAlien, 64, 64, 5, 0.12f, sceneTime, true,
                {center.x + 155.f * unit - march * 0.65f, groundY},
                enemyScale, false);

            // Soldado futurista disparando rafagas sobre la ciudad
            const sf::Vector2f soldierPos{
                center.x + 375.f * unit - march * 0.55f,
                groundY + 4.f * unit
            };
            drawAnimatedSprite(
                enemyFutureSoldier, 64, 64, 5, 0.10f, sceneTime, true,
                soldierPos, enemyScale, false);

            if (flicker > 0.52f)
            {
                drawEnergyBeam(
                    {soldierPos.x - 44.f * unit, soldierPos.y - 96.f * unit},
                    {soldierPos.x - 280.f * unit, soldierPos.y - 96.f * unit},
                    8.f * unit,
                    sf::Color(255, 90, 55, 210),
                    sf::Color(255, 240, 180, 240),
                    flicker);
            }
            break;
        }

        case SceneVisual::BadClosing:
        {
            drawPanningBackground(bgHallOfTime, viewSize, 0.72f, -15.f, sf::Color(125, 45, 62));
            drawGradientRect(
                {{0.f, 0.f}, viewSize},
                sf::Color(28, 6, 14, 140),
                sf::Color(8, 4, 10, 170));

            drawClockworkRing(center, 235.f * unit, -globalTime * 16.f, sf::Color(235, 55, 85, 120), 12);
            drawCrystalGem(
                {center.x, center.y - 102.f * unit},
                50.f * unit,
                sf::Color(215, 34, 115),
                sf::Color(255, 45, 85),
                pulse,
                true);

            drawAnimatedSprite(
                bossWalk, 64, 64, 5, 0.18f, sceneTime, true,
                {center.x, groundY + 12.f * unit}, bossScale * 0.92f, false);

            drawPixelText(
                "EL TIEMPO LE PERTENECE",
                {center.x, center.y + 18.f * unit},
                std::clamp(4.9f * unit, 2.9f, 5.6f),
                sf::Color(255, 95, 115));
            break;
        }
    }

    // Motas atmosfericas flotantes sobre la escena
    for (const StarMote& mote : motes)
    {
        const float twinkle = 0.35f + 0.65f * std::sin(globalTime * 2.5f + mote.driftPhase);
        sf::CircleShape dot(mote.radius * unit);
        dot.setOrigin({mote.radius * unit, mote.radius * unit});
        dot.setPosition({
            mote.normalizedPos.x * viewSize.x,
            mote.normalizedPos.y * viewSize.y
        });
        dot.setFillColor(sf::Color(
            scene.accentColor.r,
            scene.accentColor.g,
            scene.accentColor.b,
            clampAlpha(twinkle * 115.f)));
        window->draw(dot);
    }
}

void VideoIntroState::drawCinematicFrame(
    const sf::Vector2u& winSize,
    const sf::FloatRect& viewport,
    const StoryScene& scene)
{
    const float w = static_cast<float>(winSize.x);
    const float h = static_cast<float>(winSize.y);
    const float topBarH = viewport.position.y;
    const float bottomBarY = viewport.position.y + viewport.size.y;
    const float bottomBarH = std::max(0.f, h - bottomBarY);

    sf::RectangleShape topBar({w, topBarH});
    topBar.setPosition({0.f, 0.f});
    topBar.setFillColor(sf::Color(5, 6, 12));
    window->draw(topBar);

    sf::RectangleShape bottomBar({w, bottomBarH});
    bottomBar.setPosition({0.f, bottomBarY});
    bottomBar.setFillColor(sf::Color(5, 6, 12));
    window->draw(bottomBar);

    if (viewport.position.x > 0.f)
    {
        sf::RectangleShape leftBar({viewport.position.x, viewport.size.y});
        leftBar.setPosition({0.f, viewport.position.y});
        leftBar.setFillColor(sf::Color(5, 6, 12));
        window->draw(leftBar);

        sf::RectangleShape rightBar({w - (viewport.position.x + viewport.size.x), viewport.size.y});
        rightBar.setPosition({viewport.position.x + viewport.size.x, viewport.position.y});
        rightBar.setFillColor(sf::Color(5, 6, 12));
        window->draw(rightBar);
    }

    const float vigH = viewport.size.y * 0.14f;
    drawGradientRect(
        {viewport.position, {viewport.size.x, vigH}},
        sf::Color(5, 6, 12, 165),
        sf::Color(5, 6, 12, 0));
    drawGradientRect(
        {{viewport.position.x, bottomBarY - vigH}, {viewport.size.x, vigH}},
        sf::Color(5, 6, 12, 0),
        sf::Color(5, 6, 12, 185));

    const sf::Color frameLine = sequenceKind == SequenceKind::BadEnding
        ? sf::Color(220, 75, 95, 190)
        : sf::Color(225, 190, 110, 185);
    const sf::Color softAccent(scene.accentColor.r, scene.accentColor.g, scene.accentColor.b, 105);

    sf::RectangleShape topLine({viewport.size.x, 2.f});
    topLine.setPosition({viewport.position.x, topBarH});
    topLine.setFillColor(frameLine);
    window->draw(topLine);

    sf::RectangleShape bottomLine({viewport.size.x, 2.f});
    bottomLine.setPosition({viewport.position.x, bottomBarY - 2.f});
    bottomLine.setFillColor(frameLine);
    window->draw(bottomLine);

    const float cornerLen = std::clamp(viewport.size.x * 0.028f, 22.f, 42.f);
    const float pad = 12.f;
    const sf::Vector2f corners[4] = {
        {viewport.position.x + pad, viewport.position.y + pad},
        {viewport.position.x + viewport.size.x - pad, viewport.position.y + pad},
        {viewport.position.x + pad, bottomBarY - pad},
        {viewport.position.x + viewport.size.x - pad, bottomBarY - pad}
    };
    const sf::Vector2f dirs[4] = {{1.f, 1.f}, {-1.f, 1.f}, {1.f, -1.f}, {-1.f, -1.f}};

    for (int i = 0; i < 4; ++i)
    {
        sf::RectangleShape hArm({cornerLen, 2.5f});
        hArm.setPosition({
            dirs[i].x > 0.f ? corners[i].x : corners[i].x - cornerLen,
            dirs[i].y > 0.f ? corners[i].y : corners[i].y - 2.5f
        });
        hArm.setFillColor(frameLine);
        window->draw(hArm);

        sf::RectangleShape vArm({2.5f, cornerLen});
        vArm.setPosition({
            dirs[i].x > 0.f ? corners[i].x : corners[i].x - 2.5f,
            dirs[i].y > 0.f ? corners[i].y : corners[i].y - cornerLen
        });
        vArm.setFillColor(frameLine);
        window->draw(vArm);

        sf::CircleShape rivet(3.5f);
        rivet.setOrigin({3.5f, 3.5f});
        rivet.setPosition({
            corners[i].x + dirs[i].x * 8.f,
            corners[i].y + dirs[i].y * 8.f
        });
        rivet.setFillColor(softAccent);
        window->draw(rivet);
    }

    if (scene.visual != SceneVisual::TitleCard && !scene.title.empty())
    {
        const float titleSize = std::clamp(w / 620.f, 1.9f, 3.0f);
        drawPixelText(
            scene.title,
            {w * 0.5f, topBarH * 0.52f},
            titleSize,
            scene.accentColor);
    }
}

void VideoIntroState::drawSubtitles(
    const sf::Vector2u& winSize,
    const sf::FloatRect& viewport,
    const StoryScene& scene)
{
    const float w = static_cast<float>(winSize.x);
    const float h = static_cast<float>(winSize.y);
    const float bottomStart = viewport.position.y + viewport.size.y;
    const float bottomHeight = std::max(1.f, h - bottomStart);

    const std::size_t shown = static_cast<std::size_t>(revealChars);
    const std::size_t count1 = std::min(shown, scene.line1.size());
    const std::size_t count2 = shown > scene.line1.size()
        ? std::min(shown - scene.line1.size(), scene.line2.size())
        : 0;

    const std::string visible1 = scene.line1.substr(0, count1);
    const std::string visible2 = scene.line2.substr(0, count2);

    const float subScale = std::clamp(w / 780.f, 1.55f, 2.35f);
    const bool hasSecondLine = !scene.line2.empty();
    const float line1Y = hasSecondLine
        ? bottomStart + bottomHeight * 0.32f
        : bottomStart + bottomHeight * 0.44f;
    const float line2Y = bottomStart + bottomHeight * 0.58f;

    if (!visible1.empty())
    {
        drawPixelText(visible1, {w * 0.5f, line1Y}, subScale, sf::Color(246, 242, 232));
    }
    if (!visible2.empty())
    {
        drawPixelText(visible2, {w * 0.5f, line2Y}, subScale, sf::Color(225, 224, 218));
    }

    const float hintPulse = 0.55f + 0.45f * std::sin(globalTime * 3.2f);
    const float hintScale = std::clamp(w / 1120.f, 1.25f, 1.7f);
    drawPixelText(
        "ESPACIO SIGUIENTE  -  ESC SALTAR",
        {w * 0.5f, h - std::max(18.f, bottomHeight * 0.14f)},
        hintScale,
        sf::Color(210, 196, 162, clampAlpha(hintPulse * 175.f)));
}

void VideoIntroState::draw()
{
    const sf::Vector2u winSize = window->getSize();
    const float w = static_cast<float>(winSize.x);
    const float h = static_cast<float>(winSize.y);

    if (scenes.empty() || currentSceneIndex >= scenes.size() || w <= 1.f || h <= 1.f)
    {
        return;
    }

    const float topBarH = std::max(64.f, h * 0.11f);
    const float bottomBarH = std::max(118.f, h * 0.19f);
    const float sideMargin = std::max(24.f, w * 0.035f);
    const sf::FloatRect viewport(
        {sideMargin, topBarH},
        {std::max(1.f, w - sideMargin * 2.f), std::max(1.f, h - topBarH - bottomBarH)});

    const StoryScene& scene = scenes[currentSceneIndex];

    sf::View sceneView(sf::FloatRect({0.f, 0.f}, viewport.size));
    sceneView.setViewport(sf::FloatRect(
        {viewport.position.x / w, viewport.position.y / h},
        {viewport.size.x / w, viewport.size.y / h}));
    window->setView(sceneView);
    drawSceneArtwork(scene, viewport.size);

    window->setView(window->getDefaultView());
    drawCinematicFrame(winSize, viewport, scene);
    drawSubtitles(winSize, viewport, scene);

    if (fadeAlpha > 0.5f)
    {
        sf::RectangleShape veil({w, h});
        veil.setFillColor(sf::Color(0, 0, 0, clampAlpha(fadeAlpha)));
        window->draw(veil);
    }
}

void VideoIntroState::drawPixelText(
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
    const sf::Vector2f topLeft{
        center.x - totalWidth * 0.5f,
        center.y - totalHeight * 0.5f
    };

    sf::RectangleShape shadow({pixelSize, pixelSize});
    shadow.setFillColor(sf::Color(0, 0, 0, clampAlpha(color.a * 0.72f)));
    sf::RectangleShape px({pixelSize, pixelSize});
    px.setFillColor(color);

    for (std::size_t i = 0; i < text.size(); ++i)
    {
        const std::uint8_t* glyph = getCinemaGlyph5x7(text[i]);
        const float charX = topLeft.x + static_cast<float>(i) * charAdvance;

        for (int row = 0; row < 7; ++row)
        {
            for (int col = 0; col < 5; ++col)
            {
                if ((glyph[row] & (1 << (4 - col))) != 0)
                {
                    const float x = charX + static_cast<float>(col) * pixelSize;
                    const float y = topLeft.y + static_cast<float>(row) * pixelSize;
                    shadow.setPosition({x + pixelSize * 0.5f, y + pixelSize * 0.5f});
                    window->draw(shadow);
                    px.setPosition({x, y});
                    window->draw(px);
                }
            }
        }
    }
}