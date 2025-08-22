/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** bootstrap.hpp
*/

#ifndef BOOTSTRAP_HPP_
#define BOOTSTRAP_HPP_

#include <iostream>
#include <vector>
#include <map>
#include <cstring>
#include <string>
#include <poll.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <cstdlib>
#include <stdexcept>
#include <algorithm>
#include <memory>
#include "LoadConfig.hpp"
#include "Logger.hpp"
#include "Debugger.hpp"

// Put that in a config file
#define PORT 4040
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 100
#define MAX_Y 0.7f
#define MIN_Y 0.2f
#define MAX_X 0.9f
#define MIN_X 0.1f
#define GAME_STATE_WAITING 0
#define GAME_STATE_RUNNING 1
#define GAME_STATE_ENDED 2

class Server
{
public:
    Server(int port, const std::string &mapFile, bool debugMode);
    ~Server();
    void run();

    // Getters and setters
    std::map<int, std::pair<float, float>> getClientPositions() { return clientPositions; }
    void setClientPositions(std::map<int, std::pair<float, float>> newClientPositions) { clientPositions = newClientPositions; }

private:
    // Network variables
    int server_fd;
    struct sockaddr_in address;
    int addrlen;
    std::vector<pollfd> fds;
    std::map<int, int> client_ids;
    std::map<int, std::pair<float, float>> clientPositions;
    std::map<int, int> score;
    std::map<int, int> life;
    
    // Game state variables
    int gameState;
    bool gameStarted;

    // Global player pos
    int playersXGlobalPosition = 0;
    int tilesXGlobalPosition = 0;
    const int tileSize = 0;

    // Reader variables
    std::map<int, bool> clientReady;

    // Configuration variables
    std::string _mapFile;
    std::string _mapData;
    bool _debugMode;
    
    // Configuration variables
    int _port;
    int _bufferSize;
    int _maxClients;
    float _maxY;
    float _minY;
    float _maxX;
    float _minX;
    int _minimalPlayerRequired;

    void loadConfiguration(); // New method to load configuration

    int getConnectedClientCount() const;

    // Network logic
    bool sendData(int client_fd, const std::string &data);
    std::string sendMapToClients();
    void handleNewConnection();
    void handleClientMessage(size_t index);
    void handleCollisions();
    bool checkPlayerYBounds(float y, float windowHeight);
    std::pair<std::pair<float, float>, std::pair<int, int>> parsePositionMessage(std::string message);
    void cleanup();
};

#endif // BOOTSTRAP_HPP_
