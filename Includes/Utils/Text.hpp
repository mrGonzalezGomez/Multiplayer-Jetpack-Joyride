/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Coins.hpp
*/

#ifndef TEXT_HPP_
#define TEXT_HPP_

#include <SFML/Graphics.hpp>
#include <iostream>

class Text
{
public:
    Text(float x, float y, std::string text);
    ~Text();

    void update();
    void render(sf::RenderWindow &window);

    void setFont(const std::string &fontPath)
    {
        if (!font.loadFromFile(fontPath))
        {
            std::cerr << "Failed to load font" << std::endl;
        }
    }
    void setText(const std::string &newText)
    {
        score.setString(newText);
    }

private:
    sf::Font font;
    sf::Text score;
    float x;
    float y;
};

#endif // TEXT_HPP_
