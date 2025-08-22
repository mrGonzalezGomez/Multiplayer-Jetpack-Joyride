/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Client.cpp
*/

#include "ClientCore.hpp"

ClientCore::ClientCore() : id(0)
{
    state.x = 100.0f;
    state.y = 375.0f;

    OwnPlayerState.reset();
}

ClientCore::~ClientCore() {}

void ClientCore::setID(int newID)
{
    id = newID;
    OwnPlayerState.setID(newID);
}

int ClientCore::getID()
{
    return id;
}

void ClientCore::setPosition(float x, float y)
{
    std::lock_guard<std::mutex> lock(state.mtx);
    state.x = x;
    state.y = y;

    OwnPlayerState.setPosition({x, y});
}

std::pair<float, float> ClientCore::getPosition() const
{
    std::lock_guard<std::mutex> lock(state.mtx);
    return {state.x, state.y};
}

void ClientCore::updateOtherClientPosition(int clientID, float x, float y)
{
    std::lock_guard<std::mutex> lock(otherClientPositionsMutex);
    otherClientPositions[clientID] = {x, y};

    if (OtherPlayersState.find(clientID) == OtherPlayersState.end())
    {
        OtherPlayersState[clientID] = std::make_unique<PlayerState>();
        OtherPlayersState[clientID]->setID(clientID);
    }
    OtherPlayersState[clientID]->setPosition({x, y});
}

void ClientCore::removeOtherClient(int clientID)
{
    std::lock_guard<std::mutex> lock(otherClientPositionsMutex);
    otherClientPositions.erase(clientID);

    OtherPlayersState.erase(clientID);
}

const std::map<int, std::pair<float, float>> &ClientCore::getOtherClientPositions() const
{
    for (const auto &player : OtherPlayersState)
    {
        int clientID = player.first;
        const PlayerState &state = *player.second;
        std::cout << "Client " << clientID << ": " << state.serialize() << std::endl;
    }

    return otherClientPositions;
}

const std::map<int, std::unique_ptr<PlayerState>> &ClientCore::getOtherPlayersState() const
{
    return OtherPlayersState;
}

void ClientCore::updateOtherPlayerState(int clientID, const PlayerState &state)
{
    std::lock_guard<std::mutex> lock(otherClientPositionsMutex);
    if (OtherPlayersState.find(clientID) == OtherPlayersState.end()) {
        OtherPlayersState[clientID] = std::make_unique<PlayerState>();
    }
    *OtherPlayersState[clientID] = state; 
}
