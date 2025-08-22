/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Logger.cpp
*/

#include "Logger.hpp"

Logger &Logger::getInstance()
{
    static Logger instance;
    return instance;
}

Logger::Logger()
{
    logFile.open("log.txt", std::ios::app);
    if (!logFile.is_open())
    {
        throw std::runtime_error("Failed to open log file");
    }
}

Logger::~Logger()
{
    if (logFile.is_open())
    {
        logFile.close();
    }
}

void Logger::log(const std::string &message)
{
    if (logFile.is_open())
    {
        logFile << message << std::endl;
    }
}
