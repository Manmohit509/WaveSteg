/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** DFT
*/

#ifndef DFT_HPP
#define DFT_HPP

#include <complex>
#include <vector>
#include <cstdint>

class DFT {
public:
    DFT() = default;
    ~DFT() = default;

    std::vector<std::complex<double>> compute(const std::vector<int16_t> &samples);
    std::vector<int16_t> inverse(const std::vector<std::complex<double>> &spectres);

private:
    static int nearPower2(int n);
    static void fft(std::vector<std::complex<double>> &a, bool invert);
};

#endif /* DFT_HPP */
