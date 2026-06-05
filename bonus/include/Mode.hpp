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
#include <vector>
#include <cstdint>

class Mode {
public:
    Mode();

    static int analyze(int ac, char **av);
    static int cypher(int ac, char **av);
    static int decypher(int ac, char **av);

    const std::map<std::string, std::function<int(int, char **)>> MODES;

private:
    static constexpr int N_SEG = 1024;
    static constexpr int BITS_PER_SEG = 256;
    static constexpr double MIN_MAG = 600.0;

    static std::vector<int> messageToBits(const std::string &message);
    static std::vector<int16_t> encodePhase(const std::vector<int16_t> &samples,
        const std::vector<int> &bits);
    static std::string decodePhase(const std::vector<int16_t> &samples);
};

#endif /* MODE_HPP */
