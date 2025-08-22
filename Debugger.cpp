/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Debugger.cpp
*/

#include "Debugger.hpp"
#include <iomanip>

Debuger &Debuger::getInstance()
{
    static Debuger instance;
    return instance;
}

Debuger::Debuger() {}

Debuger::~Debuger() {}

void Debuger::log(const std::string &message, LogLevel level, bool isDebug)
{
    if (isDebug)
    {
        std::string colorPrefix;
        std::string colorReset = "\033[0m";
        switch (level)
        {
        case INFO:
            colorPrefix = "\033[1;32m";
            break;
        case WARNING:
            colorPrefix = "\033[1;33m";
            break;
        case ERROR:
            colorPrefix = "\033[1;31m";
            break;
        case DEBUG:
            colorPrefix = "\033[1;34m";
            break;
        default:
            colorPrefix = "\033[1;37m";
            break;
        }

        std::cout << colorPrefix << getLogLevelPrefix(level) << message << colorReset << std::endl;
    }
}

std::string Debuger::getLogLevelPrefix(LogLevel level) const
{
    switch (level)
    {
    case INFO:
        return "[INFO] ";
    case WARNING:
        return "[WARNING] ";
    case ERROR:
        return "[ERROR] ";
    case DEBUG:
        return "[DEBUG] ";
    default:
        return "[UNKNOWN] ";
    }
}
