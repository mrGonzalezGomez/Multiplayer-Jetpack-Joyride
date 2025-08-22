/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** LoadConfig.hpp
*/

#ifndef LOADCONFIG_HPP_
#define LOADCONFIG_HPP_

#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <sstream>

class LoadConfig
{
public:
    static LoadConfig &getInstance()
    {
        static LoadConfig instance;
        return instance;
    }

    void loadConfigFile(const std::string &filename);
    std::map<std::string, std::string> getConfig() { return _config; }
    std::vector<std::string> getKeys() { return _keys; }
    std::vector<std::string> getValues() { return _values; }

    LoadConfig(const LoadConfig &) = delete;
    LoadConfig &operator=(const LoadConfig &) = delete;

protected:
private:
    LoadConfig() = default;
    ~LoadConfig() = default;

    std::map<std::string, std::string> _config;
    std::vector<std::string> _keys;
    std::vector<std::string> _values;
};

#endif /* !LOADCONFIG_HPP_ */
