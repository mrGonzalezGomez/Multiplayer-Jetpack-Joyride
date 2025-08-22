/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** GameManager.hpp
*/

#ifndef CLIENTGAMEMANAGER_HPP_
#define CLIENTGAMEMANAGER_HPP_

#include "ClientCore.hpp"
#include "Renderer.hpp"

class ClientGameManager
{
public:
    static ClientGameManager &getInstance(ClientCore &core, Renderer &renderer)
    {
        static ClientGameManager instance(core, renderer);
        return instance;
    }

    void run();

    void setGameStarted(bool started) { gameStarted = started; }
    bool isGameStarted() const { return gameStarted; }

    void setSentReady(bool ready) { sentReady = ready; }
    bool isSentReady() const { return sentReady; }

    enum class GameState
    {
        WaitingForPlayers,
        GameStarted,
        GameEnded
    };
    
    enum class EndGameState
    {
        Win,
        Lose,
        Draw,
        None
    };

    void setEndGameState(EndGameState state) { endGameState = state; }
    EndGameState getEndGameState() const { return endGameState; }

private:
    ClientGameManager(ClientCore &core, Renderer &renderer);
    ~ClientGameManager();

    ClientCore &core;
    Renderer &renderer;

    const float _gravityFactor = 2.5f;
    const float _groundLevel = 430.0f;

    bool gameStarted;
    bool sentReady = false;

    int playersGlobalPosition = 0;

    EndGameState endGameState = EndGameState::None;

    // Delete copy constructor and assignment operator to enforce singleton
    ClientGameManager(const ClientGameManager &) = delete;
    ClientGameManager &operator=(const ClientGameManager &) = delete;
};

#endif // CLIENTGAMEMANAGER_HPP_
