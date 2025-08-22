/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Coins.cpp
*/

#include "Coins.hpp"

Coins::Coins(float x, float y, sf::Texture &texture) : x(x), y(y), collected(false)
{
    sprite.setTexture(texture);
    sprite.setTextureRect(sf::IntRect(0, 0, 1151 / 5, 171));
    float scaleX = 60.0f / (1151 / 5);
    float scaleY = 60.0f / 171;
    sprite.setScale(scaleX, scaleY);
    sprite.setPosition(x, y);
}

Coins::~Coins() {}

void Coins::update()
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
        if (frame >= 5)
            movingRight = false;
    }
    else
    {
        frame -= 1;
        if (frame <= 0)
            movingRight = true;
    }
    sprite.setTextureRect(sf::IntRect(frame * (1151 / 5), 0, 1151 / 5, 171));
}

void Coins::move(float dx, float dy)
{
    sprite.move(dx, dy);
}

void Coins::render(sf::RenderWindow &window)
{
    window.draw(sprite);
}

void Coins::isColliding()
{
}

void Coins::collect()
{
    collected = true;
    sprite.setColor(sf::Color(255, 255, 255, 0));
}
