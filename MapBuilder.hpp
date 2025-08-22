/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Map.hpp
*/

#ifndef MAP_BUILDER_HPP_
#define MAP_BUILDER_HPP_

#include <iostream>
#include <vector>
#include <sys/ioctl.h>
#include <unistd.h>

class Map
{
public:
    Map();
    ~Map();

    // Public interface
    void loadFromFile(const std::string &filePath);
    void parse();
    bool validate() const;
    std::string toString() const;

    void printMap(Map gameMap);
    void printSeparator();

private:
    // Helper methods
    void reset();
    bool hasValidBoundaries() const;
    bool hasStartPositions() const;

    // Map data
    std::vector<std::string> rawMapData;
    std::vector<std::vector<char>> parsedMap;
    int width;
    int height;
};

#endif /* !MAP_BUILDER_HPP_ */
