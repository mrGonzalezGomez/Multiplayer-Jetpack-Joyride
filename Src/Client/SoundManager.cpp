/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** SoundManager.cpp
*/

#include "SoundManager.hpp"
#include <stdexcept>
#include <iostream>

SoundManager &SoundManager::getInstance()
{
    static SoundManager instance;
    return instance;
}

SoundManager::SoundManager() : volume(100.0f), isMuted(false) {}

SoundManager::~SoundManager() {}

void SoundManager::loadSound(const std::string &name, const std::string &filepath)
{
    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile(filepath))
    {
        throw std::runtime_error("Failed to load sound: " + filepath);
    }
    soundBuffers[name] = buffer;

    sf::Sound sound;
    sound.setBuffer(soundBuffers[name]);
    sounds[name] = sound;
}

void SoundManager::playSound(const std::string &name)
{
    if (sounds.find(name) != sounds.end())
    {
        if (!isMuted)
        {
            sounds[name].setVolume(volume);
            sounds[name].play();
        }
    }
}

void SoundManager::stopSound(const std::string &name)
{
    if (sounds.find(name) != sounds.end())
    {
        sounds[name].stop();
    }
}

void SoundManager::loadMusic(const std::string &name, const std::string &filepath)
{
    auto musicFile = std::make_unique<sf::Music>();
    if (!musicFile->openFromFile(filepath))
    {
        throw std::runtime_error("Failed to load music: " + filepath);
    }
    musics[name] = std::move(musicFile);
}

void SoundManager::playMusic(const std::string &name)
{
    if (musics.find(name) != musics.end())
    {
        if (!isMuted)
        {
            musics[name]->setVolume(volume);
            musics[name]->play();
            std::cout << "Playing music: " << name << " at volume: " << volume << std::endl;
        }
        else
        {
            std::cout << "Music is muted: " << name << std::endl;
        }
    }
    else
    {
        std::cerr << "Music not found: " << name << std::endl;
    }
}

void SoundManager::stopMusic(const std::string &name)
{
    if (musics.find(name) != musics.end())
    {
        musics[name]->stop();
    }
}

void SoundManager::setVolume(float newVolume)
{
    volume = newVolume;
    for (auto &pair : sounds)
    {
        pair.second.setVolume(volume);
    }
}

void SoundManager::mute()
{
    isMuted = true;
    for (auto &pair : sounds)
    {
        pair.second.setVolume(0);
    }
}

void SoundManager::unmute()
{
    isMuted = false;
    for (auto &pair : sounds)
    {
        pair.second.setVolume(volume);
    }
}

bool SoundManager::isPlaying(const std::string &name) const
{
    if (sounds.find(name) != sounds.end())
    {
        return sounds.at(name).getStatus() == sf::Sound::Playing;
    }

    if (musics.find(name) != musics.end())
    {
        return musics.at(name)->getStatus() == sf::Music::Playing;
    }

    return false;
}
