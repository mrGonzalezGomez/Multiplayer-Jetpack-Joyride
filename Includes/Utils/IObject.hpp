/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** IObject.hpp
*/

#ifndef IOBJECT_HPP_
#define IOBJECT_HPP_

#include <SFML/Graphics.hpp>

class IObject
{
public:
    virtual ~IObject() = default;

    virtual void update() = 0;
    virtual void render(sf::RenderWindow &window) = 0;
    virtual void isColliding() = 0;
};

#endif // IOBJECT_HPP_