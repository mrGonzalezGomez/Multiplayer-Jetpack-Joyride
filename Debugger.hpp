/*
** EPITECH PROJECT, 2024
** B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
** File description:
** Debugger.hpp
*/

#ifndef DEBUGER_HPP_
#define DEBUGER_HPP_

#include <iostream>
#include <string>

class Debuger
{
public:
    enum LogLevel
    {
        INFO,
        WARNING,
        ERROR,
        DEBUG
    };
    static Debuger &getInstance();
    void log(const std::string &message, LogLevel level = INFO, bool isDebug = false);

private:
    Debuger();
    ~Debuger();
    Debuger(const Debuger &) = delete;
    Debuger &operator=(const Debuger &) = delete;

    std::string getLogLevelPrefix(LogLevel level) const;
};

#endif /* !DEBUGER_HPP_ */
