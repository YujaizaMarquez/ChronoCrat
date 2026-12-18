#pragma once

#include "include/State.hpp"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class VideoIntroState final : public State
{
public:
    enum class Completion
    {
        StartNewGame,
        Credits
    };

    VideoIntroState(sf::RenderWindow* window, Game* game);
    VideoIntroState(
        sf::RenderWindow* window,
        Game* game,
        const std::string& imageDirectory,
        Completion completion);

    void update(float deltaTime) override;
    void handleEvent(sf::Event& event) override;
    void draw() override;

private:
    enum class SequenceKind
    {
        Intro,
        GoodEnding,
        BadEnding
    };

    enum class SceneVisual
    {
        // Introduccion
        GemSanctuary,
        ZaifracturAppears,
        GemShatters,
        TimeRift,
        DarkNexus,
        HallOfTime,
        TitleCard,

        // Final bueno (victoria)
        GoodFinalDuel,
        GoodFinalBlow,
        GoodGemReunited,
        GoodErasRestored,
        GoodPortalHome,
        GoodClosing,

        // Final malo (derrota)
        BadDefeat,
        BadCorruptedGem,
        BadZaifracturReigns,
        BadErasCollapse,
        BadInvasion,
        BadClosing
    };

    struct StoryScene
    {
        SceneVisual visual;
        std::string title;
        std::string line1;
        std::string line2;
        float holdAfterTyping;
        sf::Color accentColor;
    };

    struct StarMote
    {
        sf::Vector2f normalizedPos;
        float riseSpeed;
        float driftPhase;
        float radius;
    };

    struct TextureSlot
    {
        sf::Texture texture;
        bool loaded = false;
    };

    SequenceKind sequenceKind = SequenceKind::Intro;
    Completion completion = Completion::StartNewGame;
    std::vector<StoryScene> scenes;
    std::vector<StarMote> motes;

    // Fondos reales del juego
    TextureSlot bgHallOfTime;
    TextureSlot bgPrehistory;
    TextureSlot bgMedieval;
    TextureSlot bgNightCity;
    TextureSlot bgDayCity;
    TextureSlot bgFuture;

    // Sprites reales del heroe
    TextureSlot heroWalk;
    TextureSlot heroAttack;
    TextureSlot heroFire;
    TextureSlot heroDie;

    // Sprites reales de Zaifractur (Jefe Final)
    TextureSlot bossWalk;
    TextureSlot bossAttack;
    TextureSlot bossJump;
    TextureSlot bossDie;

    // Enemigos reales de las 3 eras
    TextureSlot enemyDino;
    TextureSlot enemyKnight;
    TextureSlot enemyAlien;
    TextureSlot enemyRobot;
    TextureSlot enemyFutureSoldier;

    std::size_t currentSceneIndex = 0;
    std::size_t pendingSceneIndex = 0;

    float globalTime = 0.f;
    float sceneTime = 0.f;
    float revealChars = 0.f;
    float fadeAlpha = 255.f;

    bool fadingOut = false;
    bool fadingIn = true;
    bool ignoreEnterUntilRelease = false;
    bool finishing = false;

    void loadGameAssets();
    bool tryLoadTexture(TextureSlot& slot, const char* path);
    void initializeScenes();
    void initializeMotes();

    std::size_t getTotalTextLength(const StoryScene& scene) const;
    bool isTextFullyRevealed() const;
    void requestSceneChange(std::size_t nextIndex);
    void advanceOrReveal();
    void goToPreviousScene();
    void finishSequence();

    void drawGradientRect(
        const sf::FloatRect& area,
        const sf::Color& topColor,
        const sf::Color& bottomColor);
    void drawPanningBackground(
        const TextureSlot& bg,
        const sf::Vector2f& viewSize,
        float startFraction,
        float panSpeed,
        const sf::Color& tint);
    void drawSplitEraPanels(
        const sf::Vector2f& viewSize,
        const TextureSlot& leftBg,
        const TextureSlot& centerBg,
        const TextureSlot& rightBg,
        const sf::Color& tint,
        bool corrupted);
    void drawAnimatedSprite(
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
        bool drawShadow = true,
        const sf::Color& tint = sf::Color::White);
    void drawEnergyBeam(
        const sf::Vector2f& start,
        const sf::Vector2f& end,
        float outerWidth,
        const sf::Color& outerColor,
        const sf::Color& coreColor,
        float flicker);
    void drawClockworkRing(
        const sf::Vector2f& center,
        float radius,
        float angleDeg,
        const sf::Color& color,
        int ticks);
    void drawCrystalGem(
        const sf::Vector2f& center,
        float size,
        const sf::Color& coreColor,
        const sf::Color& glowColor,
        float pulse,
        bool corrupted);
    void drawGemShard(
        const sf::Vector2f& center,
        float size,
        float rotationDeg,
        const sf::Color& color);
    void drawPortalVortex(
        const sf::Vector2f& center,
        float radius,
        const sf::Color& outerColor,
        const sf::Color& innerColor,
        float time);
    void drawSceneArtwork(
        const StoryScene& scene,
        const sf::Vector2f& viewSize);
    void drawCinematicFrame(
        const sf::Vector2u& winSize,
        const sf::FloatRect& viewport,
        const StoryScene& scene);
    void drawSubtitles(
        const sf::Vector2u& winSize,
        const sf::FloatRect& viewport,
        const StoryScene& scene);
    void drawPixelText(
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);
};