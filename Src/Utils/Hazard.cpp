/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Hazard.cpp
*/

#include "Hazard.hpp"

Hazard::Hazard(float x, float y, sf::Texture &texture) : x(x), y(y), damaged(false)
{
    sprite.setTexture(texture);
    sprite.setTextureRect(sf::IntRect(0, 0, 421 / 4, 122));
    float scaleX = 60.0f / (421 / 4);
    float scaleY = 60.0f / 122;
    sprite.setScale(scaleX, scaleY);
    sprite.setPosition(x, y);
}

Hazard::~Hazard() {}

void Hazard::update()
{
}

void Hazard::move(float dx, float dy)
{
    sprite.move(dx, dy);
}

void Hazard::render(sf::RenderWindow &window)
{
    window.draw(sprite);
}

void Hazard::isColliding()
{
}

void Hazard::damage()
{
    damaged = true;
}
