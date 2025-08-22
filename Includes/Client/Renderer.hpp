/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Renderer.hpp
*/

#ifndef RENDERER_HPP_
#define RENDERER_HPP_

#include <SFML/Graphics.hpp>
#include "ClientCore.hpp"
#include "SoundManager.hpp"
#include "Coins.hpp"
#include "Hazard.hpp"
#include "Text.hpp"
#include <map>

class Renderer
{
public:
    Renderer(int width, int height, int framerate, float tileSize);
    ~Renderer();

    bool processEvents();
    void update(ClientCore &core);
    void render(ClientCore &core);
    void renderWaitingScreen();
    void renderGameOverScreen();
    void renderVictoryScreen();
    bool hasFocus();
    void loadTextures();
    void loadTexture(const std::string &texturePath, sf::Texture &texture);
    void loadAllSound();
    void renderMap(const std::string &mapData);
    void initializeMapObjects(const std::string &mapData);
    void animatePlayerSprite(sf::Sprite &playerSprite);
    void animateEnemySprite(sf::Sprite &enemySprite);

private:
    SoundManager &soundManager = SoundManager::getInstance();

    sf::RenderWindow window;
    std::map<int, sf::RectangleShape> otherCubes;

    // background / map
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
    sf::Sprite backgroundSpriteSecond;
    sf::Texture obstackleTexture;
    sf::Sprite obstackleSprite;
    sf::Texture coinTexture;
    sf::Sprite coinSprite;

    sf::Texture playerTexture;
    sf::Sprite playerSprite;

    sf::Texture enemyTexture;
    sf::Sprite enemySprite;

    std::vector<Coins> coins;
    std::vector<Hazard> hazards;

    float tileSize;

    std::unique_ptr<Text> scoreText;
    int score = 0;

    int life = 1;
};

#endif // RENDERER_HPP_
