/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** main.cpp
*/

#include "ClientCore.hpp"
#include "Renderer.hpp"
#include "NetworkManager.hpp"
#include "ClientGameManager.hpp"
#include "Debugger.hpp"
#include "Logger.hpp"
#include "LoadConfig.hpp"
#include <iostream>
#include <thread>
#include <unistd.h>
#include <cstdlib>
#include <getopt.h>
#include <string>

int main(int argc, char *argv[])
{
    std::string ip = "127.0.0.1";
    int port = 4040;
    bool debugMode = false;

    LoadConfig::getInstance().loadConfigFile("Configurations/ClientConfig.txt");
    auto config = LoadConfig::getInstance().getConfig();

    int opt;
    while ((opt = getopt(argc, argv, "h:p:d")) != -1)
    {
        switch (opt)
        {
        case 'h':
            ip = optarg;
            break;
        case 'p':
            port = std::stoi(optarg);
            break;
        case 'd':
            debugMode = true;
            break;
        default:
            std::cerr << "Usage: " << argv[0] << " -h <ip> -p <port> [-d]" << std::endl;
            return EXIT_FAILURE;
        }
    }

    ClientCore core;
    Renderer renderer(std::stoi(config["WIDTH"]), std::stoi(config["HEIGHT"]), std::stoi(config["FRAMERATE"]), std::stof(config["TILESIZE"]));
    NetworkManager networkManager(core, renderer, ip, port);
    ClientGameManager &gameManager = ClientGameManager::getInstance(core, renderer);

    networkManager.start();
    gameManager.run();
    networkManager.stop();

    return 0;
}
