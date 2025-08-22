/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Coins.hpp
*/

#ifndef COINS_HPP_
#define COINS_HPP_

#include "ICoins.hpp"
#include <SFML/Graphics.hpp>

class Coins : public Icoins
{
public:
    Coins(float x, float y, sf::Texture &texture);
    ~Coins() override;

    void update() override final;
    void render(sf::RenderWindow &window) override final;
    void isColliding() override final;
    void collect() override final;
    void move(float dx, float dy);
    bool isCollected() const
    {
        return collected;
    }

    const sf::Sprite &getSprite() const
    {
        return sprite;
    }

private:
    sf::Sprite sprite;
    float x;
    float y;
    bool collected;
};

#endif // COINS_HPP_
