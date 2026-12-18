#include "include/managers/AudioManager.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

float AudioManager::clampVolume(float volume)
{
    return std::clamp(volume, 0.f, 100.f);
}

void AudioManager::loadMusic(
    const std::string& id,
    const std::filesystem::path& filepath)
{
    if (id.empty())
    {
        throw std::invalid_argument("El id de musica no puede estar vacio");
    }
    if (musicTracks.has(id))
    {
        throw std::invalid_argument(
            "Ya existe una pista de musica con el id: " + id);
    }

    auto music = std::make_unique<sf::Music>();
    if (!music->openFromFile(filepath))
    {
        throw std::runtime_error(
            "No se pudo cargar la musica: " + filepath.string());
    }

    music->setVolume(musicVolume);
    if (musicTracks.insert(id, std::move(music)) == nullptr)
    {
        throw std::runtime_error(
            "No se pudo registrar la musica: " + id);
    }
}

void AudioManager::loadEffect(
    const std::string& id,
    const std::filesystem::path& filepath)
{
    if (id.empty())
    {
        throw std::invalid_argument("El id de efecto no puede estar vacio");
    }
    if (effectBuffers.has(id))
    {
        throw std::invalid_argument(
            "Ya existe un efecto con el id: " + id);
    }

    auto buffer = std::make_unique<sf::SoundBuffer>();
    if (!buffer->loadFromFile(filepath))
    {
        throw std::runtime_error(
            "No se pudo cargar el efecto: " + filepath.string());
    }

    if (effectBuffers.insert(id, std::move(buffer)) == nullptr)
    {
        throw std::runtime_error(
            "No se pudo registrar el efecto: " + id);
    }
}

void AudioManager::playMusic(const std::string& id, bool loop)
{
    std::unique_ptr<sf::Music>* music = musicTracks.search(id);
    if (music == nullptr)
    {
        throw std::invalid_argument(
            "No existe una pista de musica con el id: " + id);
    }

    if (currentMusicId == id &&
        (*music)->getStatus() != sf::SoundSource::Status::Stopped)
    {
        (*music)->setLooping(loop);
        (*music)->setVolume(musicVolume);
        return;
    }

    if (!currentMusicId.empty() && currentMusicId != id)
    {
        std::unique_ptr<sf::Music>* current =
            musicTracks.search(currentMusicId);
        if (current != nullptr && *current != nullptr)
        {
            (*current)->stop();
        }
    }

    (*music)->setLooping(loop);
    (*music)->setVolume(musicVolume);
    (*music)->play();
    currentMusicId = id;
}

void AudioManager::stopMusic()
{
    if (currentMusicId.empty())
    {
        return;
    }

    std::unique_ptr<sf::Music>* music =
        musicTracks.search(currentMusicId);
    if (music != nullptr && *music != nullptr)
    {
        (*music)->stop();
    }
    currentMusicId.clear();
}

void AudioManager::setMusicVolume(float volume)
{
    musicVolume = clampVolume(volume);
    if (!currentMusicId.empty())
    {
        std::unique_ptr<sf::Music>* music =
            musicTracks.search(currentMusicId);
        if (music != nullptr && *music != nullptr)
        {
            (*music)->setVolume(musicVolume);
        }
    }
}

float AudioManager::getMusicVolume() const
{
    return musicVolume;
}

void AudioManager::playEffect(const std::string& id)
{
    update();

    std::unique_ptr<sf::SoundBuffer>* buffer =
        effectBuffers.search(id);
    if (buffer == nullptr || *buffer == nullptr)
    {
        throw std::invalid_argument(
            "No existe un efecto con el id: " + id);
    }

    auto sound = std::make_unique<sf::Sound>(**buffer);
    sound->setVolume(effectVolume);
    sound->play();
    activeEffects.push_back(std::move(sound));
}

void AudioManager::stopAllEffects()
{
    for (const std::unique_ptr<sf::Sound>& sound : activeEffects)
    {
        sound->stop();
    }
    activeEffects.clear();
}

void AudioManager::setEffectVolume(float volume)
{
    effectVolume = clampVolume(volume);
    for (const std::unique_ptr<sf::Sound>& sound : activeEffects)
    {
        sound->setVolume(effectVolume);
    }
}

float AudioManager::getEffectVolume() const
{
    return effectVolume;
}

void AudioManager::update()
{
    for (std::size_t index = 0; index < activeEffects.size();)
    {
        if (activeEffects[index]->getStatus() ==
            sf::SoundSource::Status::Stopped)
        {
            activeEffects.erase(activeEffects.begin() + index);
        }
        else
        {
            ++index;
        }
    }
}

void AudioManager::clear()
{
    stopMusic();
    stopAllEffects();
    musicTracks.clear();
    effectBuffers.clear();
}
