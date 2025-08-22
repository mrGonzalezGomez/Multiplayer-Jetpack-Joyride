/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Map.cpp
*/

#include "MapBuilder.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>

Map::Map() : width(0), height(0) {}

Map::~Map() {}

void Map::loadFromFile(const std::string &filePath)
{
    reset();
    std::ifstream file(filePath);
    if (!file.is_open())
    {
        throw std::runtime_error("Failed to open map file: " + filePath);
    }

    std::string line;
    while (std::getline(file, line))
    {
        rawMapData.push_back(line);
    }
    file.close();
}

void Map::parse()
{
    if (rawMapData.empty())
    {
        throw std::runtime_error("Map data is empty. Load a map file first.");
    }

    std::istringstream headerStream(rawMapData[0]);
    headerStream >> width >> height;

    for (size_t i = 1; i < rawMapData.size(); ++i)
    {
        parsedMap.push_back(std::vector<char>(rawMapData[i].begin(), rawMapData[i].end()));
    }
}

bool Map::validate() const
{
    return hasValidBoundaries() && hasStartPositions();
}

std::string Map::toString() const
{
    std::ostringstream oss;
    for (const auto &row : parsedMap)
    {
        for (char cell : row)
        {
            oss << cell;
        }
        oss << '\n';
    }
    return oss.str();
}

void Map::reset()
{
    rawMapData.clear();
    parsedMap.clear();
    width = 0;
    height = 0;
}

bool Map::hasValidBoundaries() const
{
    if (parsedMap.empty())
        return false;

    for (size_t i = 0; i < parsedMap.size(); ++i)
    {
        if (i == 0 || i == parsedMap.size() - 1)
        {
            for (char cell : parsedMap[i])
            {
                if (cell != '#')
                {
                    std::cerr << "Boundary error in row " << i << ": " << std::string(parsedMap[i].begin(), parsedMap[i].end()) << std::endl;
                    return false;
                }
            }
        }
        else
        {
            if (parsedMap[i].front() != '#' || parsedMap[i].back() != '#')
            {
                std::cerr << "Boundary error in row " << i << ": " << std::string(parsedMap[i].begin(), parsedMap[i].end()) << std::endl;
                return false;
            }
        }
    }
    return true;
}

bool Map::hasStartPositions() const
{
    int startCount = 0;
    for (const auto &row : parsedMap)
    {
        startCount += std::count(row.begin(), row.end(), 'S');
    }
    return startCount >= 2;
}

void Map::printSeparator()
{
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0)
    {
        int width = w.ws_col;
        std::cout << "\033[1;34m" << std::string(width, '=') << "\033[0m\n" << std::endl;
    }
    else
    {
        std::cout << "\033[1;34m<------------------------------------->\033[0m" << std::endl;
    }
}

void Map::printMap(Map gameMap)
{
    printSeparator();
    std::cout << "\033[1;32m> Map loaded successfully\n\033[0m" << std::endl;
    printSeparator();
    std::cout << "\033[1;33m> Map:\n\033[0m" << std::endl;
    std::cout << gameMap.toString() << std::endl;
    printSeparator();
}
