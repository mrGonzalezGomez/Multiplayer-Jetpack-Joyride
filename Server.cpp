/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** bootstrap.cpp
*/

#include "Server.hpp"
#include "MapBuilder.hpp"
#include <getopt.h>
#include <time.h>
#include <chrono>

Server::Server(int port, const std::string &mapFile, bool debugMode)
    : _port(port), _mapFile(mapFile), _debugMode(debugMode)
{
    loadConfiguration();

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0)
    {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(_port);
    addrlen = sizeof(address);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0)
    {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (_debugMode)
    {
        Debuger::getInstance().log("Debug mode enabled", Debuger::INFO, _debugMode);
    }

    pollfd server_pollfd = {server_fd, POLLIN, 0};
    fds.push_back(server_pollfd);
}

Server::~Server()
{
    cleanup();
}

void Server::run()
{
    // mettre l'enum dans le .hpp
    enum class ServerState
    {
        WaitingForPlayers,
        WaitingForReady,
        GameStarted
    };

    ServerState state = ServerState::WaitingForPlayers;

    Debuger::getInstance().log("Server started on port " + std::to_string(_port), Debuger::INFO, _debugMode);

    std::chrono::time_point<std::chrono::steady_clock> gameStartTime;

    while (true)
    {
        int poll_count = poll(fds.data(), fds.size(), -1);
        if (poll_count < 0)
        {
            perror("Poll failed");
            break;
        }

        for (size_t i = 0; i < fds.size(); ++i)
        {
            if (fds[i].revents & POLLIN)
            {
                if (fds[i].fd == server_fd)
                {
                    if (getConnectedClientCount() < _maxClients)
                    {
                        handleNewConnection();
                    }
                    else
                    {
                        Debuger::getInstance().log("Maximum number of clients reached", Debuger::WARNING, _debugMode);
                    }
                }
                else
                {
                    handleClientMessage(i);
                }
            }
        }

        switch (state)
        {
        case ServerState::WaitingForPlayers:
        {
            if (getConnectedClientCount() >= _minimalPlayerRequired)
            {
                Debuger::getInstance().log("At least " + std::to_string(_minimalPlayerRequired) +
                                               " clients connected. Waiting for all clients to be ready...",
                                           Debuger::INFO, _debugMode);
                state = ServerState::WaitingForReady;
            }
            else
            {
                Debuger::getInstance().log("Waiting for at least " + std::to_string(_minimalPlayerRequired) +
                                               " clients to connect...",
                                           Debuger::INFO, _debugMode);
            }
            break;
        }

        case ServerState::WaitingForReady:
        {
            bool allReady = std::all_of(clientReady.begin(), clientReady.end(),
                                        [](const auto &pair)
                                        { return pair.second; });

            if (allReady)
            {
                Debuger::getInstance().log("All clients are ready. Starting the game...",
                                           Debuger::INFO, _debugMode);

                std::string startGameMessage = "START_GAME";
                for (const auto &client_fd : fds)
                {
                    if (client_fd.fd != server_fd)
                    {
                        if (write(client_fd.fd, startGameMessage.c_str(), startGameMessage.size()) < 0)
                        {
                            perror("Send failed");
                            Debuger::getInstance().log("Failed to send start game message to client " +
                                                           std::to_string(client_ids[client_fd.fd]),
                                                       Debuger::ERROR, _debugMode);
                        }
                    }
                }

                std::string map = sendMapToClients();
                for (const auto &client_fd : fds)
                {
                    if (client_fd.fd != server_fd)
                    {
                        size_t totalSent = 0;
                        size_t mapSize = map.size();
                        const char *mapData = map.c_str();

                        while (totalSent < mapSize)
                        {
                            ssize_t bytesSent = write(client_fd.fd, mapData + totalSent, mapSize - totalSent);
                            if (bytesSent < 0)
                            {
                                if (errno == EINTR)
                                    continue;
                                perror("Send failed");
                                break;
                            }
                            totalSent += bytesSent;
                        }

                        if (totalSent == mapSize)
                        {
                            Debuger::getInstance().log("Map sent to client " + std::to_string(client_ids[client_fd.fd]),
                                                       Debuger::INFO, _debugMode);
                        }
                        else
                        {
                            Debuger::getInstance().log("Failed to send complete map to client " +
                                                           std::to_string(client_ids[client_fd.fd]),
                                                       Debuger::ERROR, _debugMode);
                        }
                    }
                }

                gameStarted = true;
                state = ServerState::GameStarted;
                playersXGlobalPosition = 0;
            }
            else
            {
                Debuger::getInstance().log("Waiting for all clients to be ready...", Debuger::INFO, _debugMode);
            }
            break;
        }

        case ServerState::GameStarted:
        {
            playersXGlobalPosition += 1;
            handleCollisions();

            // Wait 2 seconds after the game starts before checking the death state
            if (gameStartTime.time_since_epoch().count() == 0)
            {
                gameStartTime = std::chrono::steady_clock::now();
            }

            auto elapsedTime = std::chrono::steady_clock::now() - gameStartTime;

            // Skip death state check until 2 seconds have passed
            if (std::chrono::duration_cast<std::chrono::seconds>(elapsedTime).count() < 2)
            {
                break;
            }

            // Check if the game should end
            bool allPlayersDead = std::all_of(life.begin(), life.end(),
                                              [](const auto &pair) {
                                                  return pair.second == 0;
                                              });

            if (allPlayersDead)
            {
                Debuger::getInstance().log("Game ended. Broadcasting end state messages.", Debuger::INFO, _debugMode);

                // Calculate scores and determine the winner
                int highestScore = -1;
                int winnerId = -1;
                std::string scoreMessage = "FINAL_SCORES\n";

                for (const auto &entry : score)
                {
                    // Skip player 0
                    if (entry.first == 0)
                        continue;

                    scoreMessage += "Player " + std::to_string(entry.first) + ": " + std::to_string(entry.second) + "\n";
                    if (entry.second > highestScore)
                    {
                        highestScore = entry.second;
                        winnerId = entry.first;
                    }
                }

                scoreMessage += "WINNER: Player " + std::to_string(winnerId) + " with " + std::to_string(highestScore) + " points\n";

                // Broadcast the scores and winner to all clients
                for (const auto &client_fd : fds)
                {
                    if (client_fd.fd != server_fd)
                    {
                        write(client_fd.fd, scoreMessage.c_str(), scoreMessage.size());
                    }
                }
                cleanup();
                return;
            }
            break;
        }
        }
    }
}

void Server::loadConfiguration()
{
    LoadConfig &config = LoadConfig::getInstance();
    config.loadConfigFile("Configurations/ServerConfig.txt");

    auto configMap = config.getConfig();

    _bufferSize = std::stoi(configMap["BUFFER_SIZE"]);
    _maxClients = std::stoi(configMap["MAX_CLIENTS"]);
    _maxY = std::stof(configMap["MAX_Y"]);
    _minY = std::stof(configMap["MIN_Y"]);
    _maxX = std::stof(configMap["MAX_X"]);
    _minX = std::stof(configMap["MIN_X"]);
    _minimalPlayerRequired = std::stoi(configMap["MINIMUM_PLAYERS"]);
}

int Server::getConnectedClientCount() const
{
    int count = 0;
    for (const auto &fd : fds)
    {
        if (fd.fd != server_fd)
        {
            count++;
        }
    }
    return count;
}

void Server::handleNewConnection()
{
    int new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
    if (new_socket < 0)
    {
        perror("Accept failed");
        return;
    }
    Debuger::getInstance().log("New connection accepted", Debuger::INFO, _debugMode);

    static int next_client_id = 1;
    client_ids[new_socket] = next_client_id;
    int assigned_id = next_client_id++;

    clientReady[assigned_id] = false;

    std::map<int, std::pair<float, float>> newClientPositions;
    newClientPositions[assigned_id] = {100.0f, 275.0f};
    score[assigned_id] = 0;
    life[assigned_id] = 1;

    this->setClientPositions(newClientPositions);

    std::string id_message = "ID " + std::to_string(assigned_id);
    write(new_socket, id_message.c_str(), id_message.size());

    pollfd client_pollfd = {new_socket, POLLIN, 0};
    fds.push_back(client_pollfd);
}

void Server::handleClientMessage(size_t index)
{
    char buffer[_bufferSize] = {0};
    int valread = read(fds[index].fd, buffer, _bufferSize);
    if (valread <= 0)
    {
        Debuger::getInstance().log("Client disconnected", Debuger::INFO, _debugMode);
        int client_id = client_ids[fds[index].fd];

        std::string disconnectMessage = "DISCONNECT " + std::to_string(client_id);
        for (auto &client_fd : fds)
        {
            if (client_fd.fd != server_fd && client_fd.fd != fds[index].fd)
            {
                write(client_fd.fd, disconnectMessage.c_str(), disconnectMessage.size());
            }
        }

        close(fds[index].fd);
        client_ids.erase(fds[index].fd);
        clientPositions.erase(client_id);
        score.erase(client_id);
        life.erase(client_id);
        clientReady.erase(client_id);
        fds.erase(fds.begin() + index);
        return;
    }

    buffer[valread] = '\0';
    std::string message(buffer);

    int client_id = client_ids[fds[index].fd];
    Debuger::getInstance().log("Data from client " + std::to_string(client_id) + ": " + message, Debuger::INFO, _debugMode);

    if (message == "READY" && clientReady[client_id] == false)

    {
        clientReady[client_id] = true;
        Debuger::getInstance().log("Client " + std::to_string(client_id) + " is ready", Debuger::INFO, _debugMode);
        return;
    }
    else if (message == "NEED_MAP")
    {
        std::string map = sendMapToClients();
        if (write(fds[index].fd, map.c_str(), map.size()) < 0)
        {
            perror("Send failed");
            Debuger::getInstance().log("Failed to send map to client " + std::to_string(client_id), Debuger::ERROR, _debugMode);
        }
        return;
    }
    else
    {
        auto new_position = parsePositionMessage(message).first;
        clientPositions[client_id] = new_position;
        Debuger::getInstance().log("Updated position for client " + std::to_string(client_id) + ": (" +
                                       std::to_string(new_position.first) + ", " + std::to_string(new_position.second) + ")",
                                   Debuger::INFO, _debugMode);
        auto new_score = parsePositionMessage(message).second.first;
        score[client_id] = new_score;
        auto new_life = parsePositionMessage(message).second.second;
        life[client_id] = new_life;
        Debuger::getInstance().log("Updated score/life for client " + std::to_string(client_id) + ": (" +
                                       std::to_string(new_score) + ", " + std::to_string(new_life) + ")",
                                   Debuger::INFO, _debugMode);

        if (new_life == 0)
        {
            std::string deathMessage = "DEATH " + std::to_string(client_id);
            Debuger::getInstance().log("Client " + std::to_string(client_id) + " has died. Broadcasting death message.", Debuger::INFO, _debugMode);

            for (auto &client_fd : fds)
            {
                if (client_fd.fd != server_fd)
                {
                    write(client_fd.fd, deathMessage.c_str(), deathMessage.size());
                }
            }
        }
    }

    for (auto &client_fd : fds)
    {
        if (client_fd.fd != server_fd)
        {
            std::string all_positions;
            for (const auto &client : clientPositions)
            {
                all_positions += "Client " + std::to_string(client.first) + ": " +
                                 std::to_string(client.second.first) + ", " +
                                 std::to_string(client.second.second) + " " +
                                 std::to_string(score[client.first]) + " " +
                                 std::to_string(life[client.first]) + "\n";
            }
            write(client_fd.fd, all_positions.c_str(), all_positions.size());
        }
    }
}

std::pair<std::pair<float, float>, std::pair<int, int>> Server::parsePositionMessage(std::string message)
{
    try
    {
        size_t spacePos = message.find(' ');
        if (spacePos == std::string::npos)
        {
            throw std::invalid_argument("Invalid message format");
        }

        std::string position = message.substr(spacePos + 1);

        size_t commaPos = position.find(',');
        if (commaPos == std::string::npos)
        {
            throw std::invalid_argument("Invalid position format");
        }

        float x = std::stof(position.substr(0, commaPos));
        float y = std::stof(position.substr(commaPos + 1));

        size_t secondSpacePos = position.find(' ', commaPos + 1);
        if (secondSpacePos == std::string::npos)
        {
            throw std::invalid_argument("Invalid position format");
        }
        size_t thirdSpacePos = position.find(' ', secondSpacePos + 1);
        if (thirdSpacePos == std::string::npos)
        {
            throw std::invalid_argument("Invalid score/life format");
        }

        size_t fourthSpacePos = position.find(' ', thirdSpacePos + 1);
        if (fourthSpacePos == std::string::npos)
        {
            throw std::invalid_argument("Invalid score/life format");
        }

        int score = std::stoi(position.substr(thirdSpacePos + 1));
        int life = std::stoi(position.substr(fourthSpacePos + 1));

        return {{x, y}, {score, life}};
    }
    catch (const std::exception &e)
    {
        Debuger::getInstance().log("Error parsing position message: " + message + " - " + e.what(), Debuger::ERROR, _debugMode);
        float lastX = clientPositions[client_ids[fds[0].fd]].first;
        float lastY = clientPositions[client_ids[fds[0].fd]].second;
        int lastScore = clientPositions[client_ids[fds[0].fd]].first;
        int lastLife = clientPositions[client_ids[fds[0].fd]].second;
        return {{lastX, lastY}, {lastScore, lastLife}};
    }
}

bool Server::sendData(int client_fd, const std::string &data)
{
    size_t totalSent = 0;
    size_t dataSize = data.size();
    const char *dataPtr = data.c_str();

    while (totalSent < dataSize)
    {
        ssize_t bytesSent = write(client_fd, dataPtr + totalSent, dataSize - totalSent);
        if (bytesSent < 0)
        {
            if (errno == EINTR)
            {
                continue;
            }
            perror("Send failed");
            return false;
        }
        totalSent += bytesSent;
    }

    return totalSent == dataSize;
}

std::string Server::sendMapToClients()
{
    Map gameMap;
    gameMap.loadFromFile(_mapFile);
    gameMap.parse();
    if (!gameMap.validate())
    {
        Debuger::getInstance().log("Error: Invalid map file. Cannot send map to clients.", Debuger::ERROR, _debugMode);
        return "";
    }
    std::string mapData = gameMap.toString();
    if (_mapData.empty())
    {
        this->_mapData = mapData;
    }
    Debuger::getInstance().log("Sending map data to clients...", Debuger::INFO, _debugMode);
    Debuger::getInstance().log(mapData, Debuger::INFO, _debugMode);
    for (size_t i = 0; i < mapData.size(); ++i)
    {
        if (mapData[i] == '\n')
        {
            mapData[i] = 'R';
        }
    }
    std::string mapMessage = "MAP " + mapData;
    return mapMessage;
}

void Server::cleanup()
{
    for (auto &fd : fds)
    {
        if (fd.fd != server_fd)
        {
            std::string disconnectMessage = "Server shutting down. Disconnecting...";
            write(fd.fd, disconnectMessage.c_str(), disconnectMessage.size());
        }
        close(fd.fd);
    }
    close(server_fd);
    Debuger::getInstance().log("Server cleanup complete. All clients disconnected.", Debuger::INFO, _debugMode);
}

bool Server::checkPlayerYBounds(float y, float windowHeight)
{
    float adjustedMinY = windowHeight * _minY;
    float adjustedMaxY = windowHeight * _maxY;
    return y >= adjustedMinY && y <= adjustedMaxY;
}

void Server::handleCollisions()
{
    for (auto &client : clientPositions)
    {
        int clientID = client.first;
        float x = playersXGlobalPosition;
        float y = client.second.second;

        std::pair<float, float> windowSize = {800.0f, 600.0f};

        float adjustedMinY = windowSize.second * _minY;
        float adjustedMaxY = windowSize.second * _maxY;

        if (!checkPlayerYBounds(y, windowSize.second))
        {
            clientPositions[clientID].second = std::clamp(y, adjustedMinY, adjustedMaxY);
        }
    }
}

int main(int argc, char *argv[])
{
    int port = 4040;
    std::string mapFile;
    bool debugMode = false;

    int opt;
    while ((opt = getopt(argc, argv, "p:m:d")) != -1)
    {
        switch (opt)
        {
        case 'p':
            port = std::stoi(optarg);
            break;
        case 'm':
            mapFile = optarg;
            break;
        case 'd':
            debugMode = true;
            break;
        default:
            std::cerr << "Usage: " << argv[0] << " -p <port> -m <map> [-d]" << std::endl;
            return EXIT_FAILURE;
        }
    }

    if (mapFile.empty())
    {
        std::cerr << "Usage: " << argv[0] << " -p <port> -m <map> [-d]" << std::endl;
        std::cerr << "Error: Map file must be specified with -m" << std::endl;
        return EXIT_FAILURE;
    }

    try
    {
        Map gameMap;
        gameMap.loadFromFile("Maps/FirstMap.txt");
        gameMap.parse();
        if (!gameMap.validate())
        {
            Debuger::getInstance().log("Error: Invalid map file", Debuger::ERROR, debugMode);
            return EXIT_FAILURE;
        }
        gameMap.printMap(gameMap);
    }
    catch (const std::exception &e)
    {
        Debuger::getInstance().log("Error loading map: " + std::string(e.what()), Debuger::ERROR, debugMode);
        return EXIT_FAILURE;
    }

    Server server(port, mapFile, debugMode);
    server.run();

    return EXIT_SUCCESS;
}
