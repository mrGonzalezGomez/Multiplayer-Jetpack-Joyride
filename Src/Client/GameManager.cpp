/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** GameManager.cpp
*/

#include "ClientGameManager.hpp"
#include <SFML/Window/Keyboard.hpp>
#include <iostream>
#include <thread>
#include <chrono>

ClientGameManager::ClientGameManager(ClientCore &core, Renderer &renderer)
    : core(core), renderer(renderer), gameStarted(false)
{
}

ClientGameManager::~ClientGameManager() {}

void ClientGameManager::run()
{
    float verticalVelocity = 0.0f;
    const float jumpForce = 10.0f;
    const float maxFallSpeed = 15.0f;

    while (renderer.processEvents())
    {
        if (renderer.hasFocus())
        {
            auto pos = core.getPosition();

            verticalVelocity += _gravityFactor;

            if (verticalVelocity > maxFallSpeed)
            verticalVelocity = maxFallSpeed;
        
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
            {
                verticalVelocity = -jumpForce;
            }
        
            pos.second += verticalVelocity;

            if (pos.second > _groundLevel)
            {
                pos.second = _groundLevel;
                verticalVelocity = 0.0f;
            }
            else if (pos.second < 120)
            {
                pos.second = 120.0f;
                verticalVelocity = 0.0f;
            }

            core.setPosition(pos.first, pos.second);

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
            {
                std::cout << isSentReady() << std::endl;
                setSentReady(true);
            }
        }
        if (gameStarted)
        {
            renderer.render(core);
        }
        else
        {
            renderer.renderWaitingScreen();
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
