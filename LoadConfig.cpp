/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** LoadConfig.cpp
*/

#include "LoadConfig.hpp"

void LoadConfig::loadConfigFile(const std::string &filename)
{
    std::ifstream
        file(filename);
    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream is_line(line);
        std::string key;
        if (std::getline(is_line, key, '='))
        {
            std::string value;
            if (std::getline(is_line, value))
            {
                _config[key] = value;
                _keys.push_back(key);
                _values.push_back(value);
            }
        }
    }
}
