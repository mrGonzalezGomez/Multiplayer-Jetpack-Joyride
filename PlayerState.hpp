/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** PlayerState.hpp
*/

#ifndef PLAYERSTATE_HPP_
#define PLAYERSTATE_HPP_

#include <iostream>
#include <mutex>
#include <SFML/Graphics.hpp>
#include <sstream>

class PlayerState
{
public:
    PlayerState()
        : id(0), score(0), life(0), coinsCollected(0), scoreMultiplier(1.0f),
          position({0.0f, 0.0f}), velocity({0.0f, 0.0f}), acceleration({0.0f, 0.0f}),
          isDead(false), isFlying(false) {}

    // Getters
    unsigned int getID() const { return id; }
    unsigned int getScore() const { return score; }
    unsigned int getLife() const { return life; }
    unsigned int getCoinsCollected() const { return coinsCollected; }
    float getScoreMultiplier() const { return scoreMultiplier; }
    std::pair<float, float> getPosition() const { return position; }
    std::pair<float, float> getVelocity() const { return velocity; }
    std::pair<float, float> getAcceleration() const { return acceleration; }
    bool getIsDead() const { return isDead; }
    bool getIsFlying() const { return isFlying; }
    sf::RectangleShape getRect() const { return rect; }
    sf::Sprite getSprite() const { return sprite; }
    sf::Texture getTexture() const { return texture; }

    // Setters
    void setID(unsigned int newID) { id = newID; }
    void setScore(unsigned int newScore) { score = newScore; }
    void setLife(unsigned int newLife) { life = newLife; }
    void setCoinsCollected(unsigned int newCoins) { coinsCollected = newCoins; }
    void setScoreMultiplier(float newMultiplier) { scoreMultiplier = newMultiplier; }
    void setPosition(const std::pair<float, float> &newPosition) { position = newPosition; }
    void setVelocity(const std::pair<float, float> &newVelocity) { velocity = newVelocity; }
    void setAcceleration(const std::pair<float, float> &newAcceleration) { acceleration = newAcceleration; }
    void setIsDead(bool dead) { isDead = dead; }
    void setIsFlying(bool flying) { isFlying = flying; }
    void setRect(const sf::RectangleShape &newRect) { rect = newRect; }
    void setSprite(const sf::Sprite &newSprite) { sprite = newSprite; }
    void setTexture(const sf::Texture &newTexture) { texture = newTexture; }

    PlayerState &operator=(const PlayerState &other)
    {
        if (this != &other)
        {
            id = other.id;
            score = other.score;
            life = other.life;
            coinsCollected = other.coinsCollected;
            scoreMultiplier = other.scoreMultiplier;
            position = other.position;
            isDead = other.isDead;
            isFlying = other.isFlying;
        }
        return *this;
    }

    void reset()
    {
        score = 0;
        life = 0;
        coinsCollected = 0;
        position = {0.0f, 0.0f};
        velocity = {0.0f, 0.0f};
        acceleration = {0.0f, 0.0f};
        isDead = false;
        isFlying = false;
    }

    void reassign(unsigned int newID, unsigned int newScore, unsigned int newLife, unsigned int newCoins,
                  float newMultiplier, const std::pair<float, float> &newPosition,
                  bool newIsDead, bool newIsFlying)
    {
        id = newID;
        score = newScore;
        life = newLife;
        coinsCollected = newCoins;
        scoreMultiplier = newMultiplier;
        position = newPosition;
        isDead = newIsDead;
        isFlying = newIsFlying;
    }

    std::string serialize() const
    {
        std::ostringstream oss;
        oss << "ID: " << id << ", Score: " << score << ", Life: " << life
            << ", Coins: " << coinsCollected << ", Multiplier: " << scoreMultiplier
            << ", Position: (" << position.first << ", " << position.second << ")"
            << ", IsDead: " << (isDead ? "true" : "false")
            << ", IsFlying: " << (isFlying ? "true" : "false");
        return oss.str();
    }

    void deserialize(const std::string &data)
    {
        std::istringstream iss(data);
        std::string token;

        std::getline(iss, token, ',');
        id = std::stoi(token);
        std::getline(iss, token, ',');
        score = std::stoi(token);
        std::getline(iss, token, ',');
        life = std::stoi(token);
        std::getline(iss, token, ',');
        coinsCollected = std::stoi(token);
        std::getline(iss, token, ',');
        scoreMultiplier = std::stof(token);
        std::getline(iss, token, ',');
        position.first = std::stof(token);
        std::getline(iss, token, ',');
        position.second = std::stof(token);
        std::getline(iss, token, ',');
        std::getline(iss, token, ',');
        isDead = std::stoi(token);
        std::getline(iss, token, ',');
        isFlying = std::stoi(token);
    }

private:
    unsigned int id;
    unsigned int score;
    unsigned int life;
    unsigned int coinsCollected;
    float scoreMultiplier;
    std::string username;
    std::pair<float, float> position;
    std::pair<float, float> velocity;
    std::pair<float, float> acceleration;
    sf::RectangleShape rect;
    sf::Sprite sprite;
    sf::Texture texture;
    bool isDead;
    bool isFlying;
    std::mutex mtx;
    std::pair<float, float> lastPosition;
    std::pair<float, float> windowSize;
};

#endif /* !PLAYERSTATE_HPP_ */
