/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** SoundManager.hpp
*/

#ifndef SOUNDMANAGER_HPP_
#define SOUNDMANAGER_HPP_

#include <SFML/Audio.hpp>
#include <string>
#include <map>
#include <memory>

class SoundManager
{
public:
    static SoundManager &getInstance();

    void loadSound(const std::string &name, const std::string &filepath);
    void playSound(const std::string &name);
    void stopSound(const std::string &name);
    void loadMusic(const std::string &name, const std::string &filepath);
    void playMusic(const std::string &name);
    void stopMusic(const std::string &name);
    void setVolume(float newVolume);
    void mute();
    void unmute();
    bool isPlaying(const std::string &name) const;

private:
    SoundManager();
    ~SoundManager();

    std::map<std::string, sf::SoundBuffer> soundBuffers;
    std::map<std::string, sf::Sound> sounds;
    std::map<std::string, std::unique_ptr<sf::Music>> musics;
    float volume;
    bool isMuted;
};

#endif // SOUNDMANAGER_HPP_
