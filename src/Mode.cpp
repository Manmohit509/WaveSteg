/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** Mode
*/

#include "Mode.hpp"
#include "WavFile.hpp"
#include "DFT.hpp"
#include "Errors.hpp"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cmath>

Mode::Mode() : MODES({
    {"--analyze", Mode::analyze},
    {"-a",        Mode::analyze},
}) {}

int Mode::analyze(int ac, char **av)
{
    if (ac != 4)
        throw ParsingError("Usage: --analyze IN_FILE N");
    int n = 0;
    try {
        n = std::stoi(av[3]);
    } catch (const std::exception &) {
        throw ParsingError("N must be a valid integer");
    }
    if (n <= 0)
        throw ParsingError("N must be greater than 0");

    WavFile wav;
    wav.parseHeader(av[2]);
    DFT dft;
    std::vector<std::complex<double>> spectres = dft.compute(wav.getSamples());

    int N = spectres.size();
    uint32_t sampleRate = wav.getHeader().SamplesPerSec;
    std::vector<std::pair<double, double>> freqs(N / 2);
    for (int k = 1; k < N / 2; k++) {
        double freq = (double)k * sampleRate / N;
        double mag = std::abs(spectres[k]);
        freqs.push_back({freq, mag});
    }

    std::sort(freqs.begin(), freqs.end(), [](const auto &a, const auto &b) {
        return a.second > b.second;
    });

    std::cout << "Top " << n << " frequencies:" << std::endl;
    for (std::size_t i = 0; i < (std::size_t)n && i < freqs.size(); i++)
        std::cout << std::fixed << std::setprecision(1) << freqs[i].first << " Hz" << std::endl;
    return 0;
}
