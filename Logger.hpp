/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Logger.hpp
*/

#ifndef LOGGER_HPP_
#define LOGGER_HPP_

#include <iostream>
#include <fstream>
#include <string>

class Logger
{
public:
    static Logger &getInstance();
    void log(const std::string &message);

private:
    Logger(); // Private constructor
    ~Logger();
    Logger(const Logger &) = delete;
    Logger &operator=(const Logger &) = delete;

    std::ofstream logFile;
};

#endif /* !LOGGER_HPP_ */
