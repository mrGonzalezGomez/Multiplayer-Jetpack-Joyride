/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Client.hpp
*/

#ifndef CLIENTCORE_HPP_
#define CLIENTCORE_HPP_

#include <map>
#include <mutex>
#include <SFML/Graphics.hpp>
#include <string>
#include <utility>
#include <memory>
#include "PlayerState.hpp"

class ClientCore
{
public:
    struct CubeState
    {
        float x;
        float y;
        mutable std::mutex mtx;
    };

    ClientCore();
    ~ClientCore();

    void setID(int newID);
    int getID();

    PlayerState &getOwnPlayerState() { return OwnPlayerState; }

    void setPosition(float x, float y);
    std::pair<float, float> getPosition() const;
    void updateOtherClientPosition(int clientID, float x, float y);
    void removeOtherClient(int clientID);
    const std::map<int, std::pair<float, float>> &getOtherClientPositions() const;
    void updateOtherPlayerState(int clientID, const PlayerState &state);
    const std::map<int, std::unique_ptr<PlayerState>> &getOtherPlayersState() const;
    void setMap(const std::string &map) { this->map = map; }
    const std::string &getMap() const { return map; }

private:
    int id;
    CubeState state;
    std::map<int, std::pair<float, float>> otherClientPositions;
    std::mutex otherClientPositionsMutex;

    PlayerState OwnPlayerState;
    std::map<int, std::unique_ptr<PlayerState>> OtherPlayersState;
    std::string map;
};

#endif // CLIENTCORE_HPP_
