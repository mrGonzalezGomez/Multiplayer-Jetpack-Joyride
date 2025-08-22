/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Renderer.cpp
*/

#include "Renderer.hpp"
#include <iostream>

Renderer::Renderer(int width, int height, int framerate, float tilesize) : window(sf::VideoMode(width, height), "Jetpack Faveee"), tileSize(tilesize)
{
    window.setFramerateLimit(framerate);
    loadTextures();
    loadAllSound();
}

Renderer::~Renderer() {}

bool Renderer::processEvents()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            window.close();
            return false;
        }
    }
    return true;
}

bool Renderer::hasFocus()
{
    return window.hasFocus();
}

void Renderer::render(ClientCore &core)
{
    if (SoundManager::getInstance().isPlaying("waiting") && !SoundManager::getInstance().isPlaying("theme"))
    {
        SoundManager::getInstance().stopMusic("waiting");
        SoundManager::getInstance().playMusic("theme");
    }

    update(core);

    window.clear();

    window.draw(backgroundSprite);
    window.draw(backgroundSpriteSecond);

    renderMap(core.getMap());

    animateEnemySprite(enemySprite);
    animatePlayerSprite(playerSprite);

    const auto &otherPlayersState = core.getOtherPlayersState();
    for (const auto &player : otherPlayersState)
    {
        window.draw(enemySprite);
    }
    window.draw(playerSprite);
    scoreText->render(window);
    window.display();
}

void Renderer::update(ClientCore &core)
{
    PlayerState &ownState = core.getOwnPlayerState();

    for (auto &coin : coins)
    {
        if (playerSprite.getGlobalBounds().intersects(coin.getSprite().getGlobalBounds()))
        {
            if (!coin.isCollected())
            {
                coin.collect();
                score += 10;
                scoreText->setText("Score: " + std::to_string(score));
                std::cout << "Coin collected! Score: " << score << std::endl;
                ownState.setScore(score);
            }
        }
    }

    for (auto &hazard : hazards)
    {
        if (playerSprite.getGlobalBounds().intersects(hazard.getSprite().getGlobalBounds()))
        {
            hazard.damage();
            std::cout << "Player hit by hazard!" << std::endl;
            if (life > 0)
                life -= 1;
        }
    }

    ownState.setLife(life);

    backgroundSprite.move(-10, 0);
    backgroundSpriteSecond.move(-10, 0);

    if (backgroundSprite.getPosition().x <= -3037)
    {
        backgroundSprite.setPosition(backgroundSpriteSecond.getPosition().x + 3037, 0);
    }
    if (backgroundSpriteSecond.getPosition().x <= -3037)
    {
        backgroundSpriteSecond.setPosition(backgroundSprite.getPosition().x + 3037, 0);
    }

    for (auto &coin : coins)
    {
        coin.move(-10, 0);
    }
    for (auto &hazard : hazards)
    {
        hazard.move(-10, 0);
    }


    auto pos = core.getPosition();
    playerSprite.setPosition(pos.first, pos.second);


    const auto &otherPlayersState = core.getOtherPlayersState();
    for (const auto &player : otherPlayersState)
    {
        int clientID = player.first;
        PlayerState &state = *player.second;
        enemySprite.setPosition(state.getPosition().first, state.getPosition().second);
    }
}

void Renderer::renderWaitingScreen()
{
    if (!SoundManager::getInstance().isPlaying("waiting"))
    {
        SoundManager::getInstance().playMusic("waiting");
    }

    window.clear();

    std::string waitingText = "Waiting for players...\nPress 'R' to Ready";
    sf::Font font;
    if (!font.loadFromFile("Assets/jetpack_font.ttf"))
    {
        std::cerr << "Failed to load font" << std::endl;
        return;
    }
    sf::Text text(waitingText, font, 50);
    text.setFillColor(sf::Color::White);
    text.setPosition(window.getSize().x / 2 - text.getGlobalBounds().width / 2,
                     window.getSize().y / 2 - text.getGlobalBounds().height / 2);
    window.draw(text);
    window.display();
}

void Renderer::renderGameOverScreen()
{
    window.clear();

    std::string gameOverText = "Game Over\nPress 'R' to Restart";
    sf::Font font;
    if (!font.loadFromFile("Assets/jetpack_font.ttf"))
    {
        std::cerr << "Failed to load font" << std::endl;
        return;
    }
    sf::Text text(gameOverText, font, 50);
    text.setFillColor(sf::Color::White);
    text.setPosition(window.getSize().x / 2 - text.getGlobalBounds().width / 2,
                     window.getSize().y / 2 - text.getGlobalBounds().height / 2);
    window.draw(text);
    window.display();
}

void Renderer::renderVictoryScreen()
{
    window.clear();

    std::string victoryText = "You Win!\nPress 'R' to Restart";
    sf::Font font;
    if (!font.loadFromFile("Assets/jetpack_font.ttf"))
    {
        std::cerr << "Failed to load font" << std::endl;
        return;
    }
    sf::Text text(victoryText, font, 50);
    text.setFillColor(sf::Color::White);
    text.setPosition(window.getSize().x / 2 - text.getGlobalBounds().width / 2,
                     window.getSize().y / 2 - text.getGlobalBounds().height / 2);
    window.draw(text);
    window.display();
}

void Renderer::loadTextures()
{
    loadTexture("Assets/background.png", backgroundTexture);
    backgroundSprite.setTexture(backgroundTexture);
    backgroundSprite.setPosition(0, 0);
    backgroundSpriteSecond.setTexture(backgroundTexture);
    backgroundSpriteSecond.setPosition(1727, 0);
    loadTexture("Assets/player_sprite_sheet.png", playerTexture);
    playerSprite.setTexture(playerTexture);
    playerSprite.setPosition(0, 0);
    playerSprite.setTextureRect(sf::IntRect(0, 0, 538 / 4, 803 / 5 - 20));
    playerSprite.setScale(0.5f, 0.5f);
    loadTexture("Assets/player_sprite_sheet2.png", enemyTexture);
    enemySprite.setTexture(enemyTexture);
    enemySprite.setPosition(0, 0);
    enemySprite.setTextureRect(sf::IntRect(0, 0, 538 / 4, 803 / 5 - 20));
    enemySprite.setScale(0.5f, 0.5f);
    loadTexture("Assets/zapper_sprite_sheet.png", obstackleTexture);
    obstackleSprite.setTexture(obstackleTexture);
    obstackleSprite.setPosition(0, 0);
    obstackleSprite.setTextureRect(sf::IntRect(0, 0, 538 / 4, 803 / 5 - 20));
    obstackleSprite.setScale(0.5f, 0.5f);
    loadTexture("Assets/coins_sprite_sheet.png", coinTexture);
    coinSprite.setTexture(coinTexture);
    coinSprite.setPosition(0, 0);
    coinSprite.setTextureRect(sf::IntRect(0, 0, 538 / 4, 803 / 5 - 20));
    coinSprite.setScale(0.5f, 0.5f);
    scoreText = std::make_unique<Text>(10, 10, "0");
}

void Renderer::loadTexture(const std::string &texturePath, sf::Texture &texture)
{
    if (!texture.loadFromFile(texturePath))
    {
        std::cerr << "Failed to load texture: " << texturePath << std::endl;
    }
}

void Renderer::loadAllSound()
{
    soundManager.loadMusic("theme", "Assets/theme.ogg");
    soundManager.loadMusic("waiting", "Assets/waiting-music.wav");
    soundManager.loadSound("jetpack", "Assets/jetpack.ogg");
    soundManager.loadSound("start", "Assets/jetpack_start.wav");
    soundManager.loadSound("stop", "Assets/jetpack_stop.wav");
    soundManager.loadSound("lp", "Assets/jetpack_lp.wav");
    soundManager.loadSound("coin", "Assets/coin_pickup_1.wav");
    soundManager.loadSound("zap", "Assets/dud_zapper_pop.wav");
}

void Renderer::renderMap(const std::string &mapData)
{
    float x = 0.0f, y = 0.0f;

    for (char c : mapData)
    {
        if (c == '\n')
        {
            y += tileSize;
            x = 0.0f;
            continue;
        }

        sf::RectangleShape tile(sf::Vector2f(tileSize, tileSize));
        tile.setFillColor(sf::Color::Transparent);
        tile.setOutlineThickness(1);
        tile.setPosition(x, y);

        if (c == '#')
        {
            tile.setOutlineColor(sf::Color::Green); // Wall
        }
        else if (c == 'S')
        {
            tile.setOutlineColor(sf::Color::Red); // Start position
        }
        else
        {
            tile.setOutlineColor(sf::Color::Transparent); // Empty space
        }

        window.draw(tile);
        x += tileSize;
    }

    // count the number of coins and hazards
    int coinCount = 0;
    int hazardCount = 0;
    for (char c : mapData)
    {
        if (c == '*')
            coinCount++;
        else if (c == 'E')
            hazardCount++;
    }
    // if there are not enough coins and hazards, initialize them
    if (coins.size() < coinCount || hazards.size() < hazardCount && !mapData.empty())
    {
        std::cout << "Initializing map objects..." << std::endl;
        std::cout << mapData << std::endl;
        initializeMapObjects(mapData);
    }

    for (auto &coin : coins)
    {
        coin.render(window);
    }
    for (auto &hazard : hazards)
    {
        hazard.render(window);
    }
}

void Renderer::initializeMapObjects(const std::string &mapData)
{
    float x = 0.0f, y = 0.0f;

    for (char c : mapData)
    {
        if (c == '\n' || c == 'R')
        {
            y += tileSize;
            x = 0.0f;
            continue;
        }

        if (c == '*')
        {
            coins.emplace_back(x, y, coinTexture);
        }
        else if (c == 'E')
        {
            hazards.emplace_back(x, y, obstackleTexture);
        }
        else if (c == 'S')
        {
        }
        else if (c == '#')
        {
        }
        else
        {
        }

        x += tileSize;
    }
}

void Renderer::animatePlayerSprite(sf::Sprite &playerSprite)
{
    static int frame = 0;
    static bool movingRight = true;
    static int frameDelay = 0;
    const int maxFrameDelay = 5;

    if (frameDelay < maxFrameDelay)
    {
        frameDelay++;
        return;
    }
    frameDelay = 0;

    if (movingRight)
    {
        frame += 1;
        if (frame >= 3)
            movingRight = false;
    }
    else
    {
        frame -= 1;
        if (frame <= 0)
            movingRight = true;
    }
    playerSprite.setTextureRect(sf::IntRect(frame * (538 / 4), 0, 538 / 4, 803 / 5 - 20));
}

void Renderer::animateEnemySprite(sf::Sprite &enemySprite)
{
    static int frame = 0;
    static bool movingRight = true;
    static int frameDelay = 0;
    const int maxFrameDelay = 5;

    if (frameDelay < maxFrameDelay)
    {
        frameDelay++;
        return;
    }
    frameDelay = 0;

    if (movingRight)
    {
        frame += 1;
        if (frame >= 3)
            movingRight = false;
    }
    else
    {
        frame -= 1;
        if (frame <= 0)
            movingRight = true;
    }
    enemySprite.setTextureRect(sf::IntRect(frame * (538 / 4), 0, 538 / 4, 803 / 5 - 20));
}