/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Text.cpp
*/

#include "Text.hpp"

Text::Text(float x, float y, std::string text)
{
    if (!font.loadFromFile("Assets/jetpack_font.ttf"))
    {
        std::cerr << "Failed to load font" << std::endl;
        return;
    }
    score.setFont(font);
    score.setCharacterSize(24);
    score.setFillColor(sf::Color::White);
    score.setString("Score: " + text);
    score.setPosition(10, 10);
}

Text::~Text() {}

void Text::update() {}

void Text::render(sf::RenderWindow &window)
{
    window.draw(score);
}
