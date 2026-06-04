/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** main
*/

#include "Mode.hpp"
#include <iostream>
#include <string>

static const std::string USAGE =
    "USAGE\n"
    "    ./stone_analysis [--analyze | -a] IN_FILE N\n"
    "                    [--cypher  | -c] IN_FILE OUT_FILE MESSAGE\n"
    "                    [--decypher| -d] IN_FILE\n"
    "\n"
    "DESCRIPTION\n"
    "    IN_FILE    An audio file to be analyzed\n"
    "    OUT_FILE   Output audio file of the cypher mode\n"
    "    MESSAGE    The message to hide in the audio file\n"
    "    N          Number of top frequencies to display\n";

int main(int ac, char **av)
{
    if (ac == 1 || (ac == 2 && std::string(av[1]) == "--help")) {
        std::cout << USAGE;
        return 0;
    }

    Mode mode;
    std::string flag = av[1];
    if (mode.MODES.find(flag) == mode.MODES.end()) {
        std::cerr << "Error: unknown mode '" << flag << "'\n" << USAGE;
        return 84;
    }
    try {
        return mode.MODES.at(flag)(ac, av);
    } catch (const std::exception &e) {
        std::cerr << e.what() << "\n";
        return 84;
    }
}
