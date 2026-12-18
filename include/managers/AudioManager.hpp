#pragma once

#include <SFML/Audio.hpp>
#include <map.hpp>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

class AudioManager
{
public:
    AudioManager() = default;
    ~AudioManager() = default;

    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    void loadMusic(
        const std::string& id,
        const std::filesystem::path& filepath);
    void loadEffect(
        const std::string& id,
        const std::filesystem::path& filepath);

    void playMusic(
        const std::string& id,
        bool loop = true);
    void stopMusic();
    void setMusicVolume(float volume);
    float getMusicVolume() const;

    void playEffect(const std::string& id);
    void stopAllEffects();
    void setEffectVolume(float volume);
    float getEffectVolume() const;

    void update();
    void clear();

private:
    using MusicTable = Designar::HashMap<
        std::string,
        std::unique_ptr<sf::Music>,
        std::equal_to<std::string>,
        Designar::SeparateChainingHashTable>;
    using EffectTable = Designar::HashMap<
        std::string,
        std::unique_ptr<sf::SoundBuffer>,
        std::equal_to<std::string>,
        Designar::SeparateChainingHashTable>;

    MusicTable musicTracks;
    EffectTable effectBuffers;
    std::vector<std::unique_ptr<sf::Sound>> activeEffects;
    std::string currentMusicId;
    float musicVolume = 100.f;
    float effectVolume = 100.f;

    static float clampVolume(float volume);
};
