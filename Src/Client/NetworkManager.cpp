/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** NetworkManager.cpp
*/

#include "NetworkManager.hpp"
#include "ClientGameManager.hpp"
#include "Renderer.hpp"
#include <iostream>
#include <sstream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <cstdlib>

#define BUFFER_SIZE 1024

NetworkManager::NetworkManager(ClientCore &core, Renderer &renderer, const std::string &serverIP, int port)
    : core(core), renderer(renderer), serverIP(serverIP), port(port), isRunning(false)
{
}

NetworkManager::~NetworkManager()
{
    stop();
    if (networkThread.joinable())
        networkThread.join();
}

void NetworkManager::start()
{
    isRunning = true;
    networkThread = std::thread(&NetworkManager::run, this);
}

void NetworkManager::stop()
{
    isRunning = false;
}

std::string NetworkManager::removeAlphaChars(const std::string &input)
{
    std::string output;
    for (char c : input)
    {
        if (std::isdigit(c) || c == '.' || c == ',')
            output += c;
    }
    return output;
}

void NetworkManager::run()
{
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        std::cerr << "Socket creation error" << std::endl;
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, serverIP.c_str(), &serv_addr.sin_addr) <= 0)
    {
        std::cerr << "Invalid address/ Address not supported" << std::endl;
        return;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        std::cerr << "Connection Failed" << std::endl;
        return;
    }

    int valread = read(sock, buffer, BUFFER_SIZE);
    if (valread > 0)
    {
        buffer[valread] = '\0';
        std::cout << "Assigned ID from server: " << buffer << std::endl;

        std::string id_str(buffer);
        size_t space_pos = id_str.find(' ');
        if (space_pos != std::string::npos)
        {
            int id = std::stoi(id_str.substr(space_pos + 1));
            core.setID(id);
        }
        else
        {
            std::cerr << "Invalid ID format received from server: " << id_str << std::endl;
            return;
        }
    }

    static bool gameStarted = false;

    while (isRunning)
    {
        if (!gameStarted && ClientGameManager::getInstance(core, renderer).isSentReady())
        {
            std::string readyMessage = "READY";
            write(sock, readyMessage.c_str(), readyMessage.size());
            std::cout << "Sent ready acknowledgment to server." << std::endl;
        }
        if (core.getMap().empty())
        {
            std::string mapRequest = "NEED_MAP";
            write(sock, mapRequest.c_str(), mapRequest.size());
            std::cout << "Requested map from server." << std::endl;
        }

        PlayerState ownState;
        ownState.setID(core.getID());
        ownState.setPosition(core.getPosition());
        ownState.setScore(core.getOwnPlayerState().getScore());
        ownState.setLife(core.getOwnPlayerState().getLife());
        std::cout << "Life : " << ownState.getLife() << std::endl;

        auto pos2 = ownState.getPosition();
        int first = static_cast<int>(pos2.first);
        int second = static_cast<int>(pos2.second);
        std::string message2 = std::to_string(ownState.getID()) + " " +
                               std::to_string(first) + ", " + std::to_string(second) + " " +
                               std::to_string(ownState.getScore()) + " " +
                               std::to_string(ownState.getLife());
        if (!core.getMap().empty())
            write(sock, message2.c_str(), message2.size());
        std::cout << "Score: " << ownState.getScore() << std::endl;

        valread = read(sock, buffer, BUFFER_SIZE);
        if (valread > 0)
        {
            buffer[valread] = '\0';
            std::string serverResponse(buffer);

            std::istringstream responseStream(serverResponse);
            std::string line;
            while (std::getline(responseStream, line))
            {
                if (line.rfind("DISCONNECT ", 0) == 0)
                {
                    int clientID = std::stoi(line.substr(11));
                    core.removeOtherClient(clientID);
                    std::cout << "Client " << clientID << " disconnected. Removed from display." << std::endl;
                }
                else if (line.rfind("Client ", 0) == 0 && core.getMap() != "")
                {
                    size_t colonPos = line.find(":");
                    if (colonPos != std::string::npos)
                    {
                        int clientID = std::stoi(line.substr(7, colonPos - 7));
                        if (clientID == core.getID())
                            continue;

                        std::string position = line.substr(colonPos + 1);
                        size_t commaPos = position.find(",");
                        size_t spacePos1 = position.find(" ", commaPos + 1);
                        size_t spacePos2 = position.find(" ", spacePos1 + 1);
                        size_t spacePos3 = position.find(" ", spacePos2 + 1);

                        if (commaPos != std::string::npos && spacePos1 != std::string::npos && spacePos2 != std::string::npos)
                        {
                            float x = std::stof(position.substr(0, commaPos));
                            float y = std::stof(position.substr(commaPos + 1));
                            int score = std::stoi(position.substr(spacePos2 + 1));
                            int life = std::stoi(position.substr(spacePos3 + 1));
                            core.updateOtherClientPosition(clientID, x, y);
                            std::cout << "Other client position: " << x << ", " << y << std::endl;
                            std::cout << "Other client score: " << score << std::endl;
                            std::cout << "Other client life: " << life << std::endl;
                        }
                    }
                }
                else if (line.rfind("DEATH ", 0) == 0)
                {
                    int clientID = std::stoi(line.substr(6));
                    std::cout << "Client " << clientID << " has died." << std::endl;

                    if (clientID == core.getID())
                    {
                        std::cout << "You have died!" << std::endl;
                        ClientGameManager::getInstance(core, renderer).setEndGameState(ClientGameManager::EndGameState::Lose);
                    }
                    else
                    {
                        std::cout << "Client " << clientID << " has died." << std::endl;
                        core.removeOtherClient(clientID);
                    }
                }
                else if (line.rfind("PLAYER_STATE ", 0) == 0 && core.getMap() != "")
                {
                    std::string playerState = line.substr(13);
                    PlayerState otherPlayerState;
                    otherPlayerState.deserialize(playerState);
                    core.updateOtherClientPosition(otherPlayerState.getID(), otherPlayerState.getPosition().first, otherPlayerState.getPosition().second);
                    std::cout << "Player state: " << playerState << std::endl;
                }
                else if (line.rfind("START_GAME", 0) == 0)
                {
                    std::cout << "Game started!" << std::endl;
                    ClientGameManager::getInstance(core, renderer).setGameStarted(true);
                    gameStarted = true;
                }
                else if (line.rfind("VICTORY", 0) == 0)
                {
                    std::cout << "Game ended! You win!" << std::endl;
                    ClientGameManager::getInstance(core, renderer).setEndGameState(ClientGameManager::EndGameState::Win);
                }
                else if (line.rfind("DEFEAT", 0) == 0)
                {
                    std::cout << "Game ended! You lose!" << std::endl;
                    ClientGameManager::getInstance(core, renderer).setEndGameState(ClientGameManager::EndGameState::Lose);
                }
                else if (line.rfind("MAP", 0) == 0)
                {
                    std::string mapData = line.substr(4);
                    std::replace(mapData.begin(), mapData.end(), 'R', '\n'); // replace R with \n
                    core.setMap(mapData);
                    std::cout << "Map data received: " << mapData << std::endl;
                }
                else if (line.rfind("FINAL_SCORES", 0) == 0)
                {
                    std::cout << "Game Over! Final Scores:\n";
                    while (std::getline(responseStream, line) && !line.empty())
                    {
                        std::cout << line << std::endl;
                    }
                }
                else if (line.rfind("Server shutting down.", 0) == 0)
                {
                    std::cout << "Server message: " << line << std::endl;
                    isRunning = false;
                }
                else
                {
                    std::cerr << "Unknown message from server: " << line << std::endl;
                }
            }
        }
        usleep(10000); // 10ms
    }
    close(sock);
}
