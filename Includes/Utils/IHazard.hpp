/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** IHazard.hpp
*/

#ifndef IHazard_HPP_
#define IHazard_HPP_

#include "IObject.hpp"

class IHazard : public IObject
{
public:
    virtual ~IHazard() = default;

    virtual void render(sf::RenderWindow &window) = 0;
    virtual void damage() = 0;
};

#endif // IHazard_HPP_
