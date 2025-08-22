/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** NetworkManager.hpp
*/

#ifndef NETWORKMANAGER_HPP_
#define NETWORKMANAGER_HPP_

#include "ClientCore.hpp"
#include "Renderer.hpp"
#include <atomic>
#include <thread>
#include <string>

class NetworkManager
{
public:
    NetworkManager(ClientCore &core, Renderer &renderer, const std::string &serverIP, int port);
    ~NetworkManager();

    void start();
    void stop();
    // Network thread main loop.
    void run();

private:
    ClientCore &core;
    Renderer &renderer;
    std::string serverIP;
    int port;
    std::atomic<bool> isRunning;
    std::thread networkThread;

    // Utility function (kept from original code).
    std::string removeAlphaChars(const std::string &input);
};

#endif // NETWORKMANAGER_HPP_
