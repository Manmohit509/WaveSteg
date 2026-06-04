/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** Mode
*/

#ifndef MODE_HPP
#define MODE_HPP

#include <string>
#include <map>
#include <functional>

class Mode {
public:
    Mode();

    static int analyze(int ac, char **av);

    const std::map<std::string, std::function<int(int, char **)>> MODES;
};

#endif /* MODE_HPP */
