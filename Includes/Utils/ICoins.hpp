/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** ICoins.hpp
*/

#ifndef ICOINS_HPP_
#define ICOINS_HPP_

#include "IObject.hpp"

class Icoins : IObject
{
public:
    virtual ~Icoins() = default;

    virtual void render(sf::RenderWindow &window) = 0;
    virtual void collect() = 0;
};

#endif // ICOINS_HPP_
