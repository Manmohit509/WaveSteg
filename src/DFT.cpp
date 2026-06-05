/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** DFT
*/

#include "DFT.hpp"
#include <cmath>
#include <math.h>
#include <algorithm>

std::vector<std::complex<double>> DFT::compute(const std::vector<int16_t> &samples)
{
    int N = samples.size();
    std::vector<std::complex<double>> spectres(N);
    double angle = 0;
    std::complex<double> tmp = 0;


    for (int k = 0; k < N; k++) {
        for (int n = 0; n < N; n++) {
            angle = -2.0 * M_PI * k * n / N;
            tmp = {std::cos(angle), std::sin(angle)};
            spectres[k] += (double)samples[n] * tmp;
        }
    }
    return spectres;
}

std::vector<int16_t> DFT::inverse(const std::vector<std::complex<double>> &spectres)
{
    int N = spectres.size();
    std::vector<int16_t> samples(N);
    double angle = 0;
    std::complex<double> sum = 0;
    std::complex<double> tmp = 0;

    for (int n = 0; n < N; n++) {
        sum = 0;
        for (int k = 0; k < N; k++) {
            angle = 2.0 * M_PI * k * n / N;
            tmp = {std::cos(angle), std::sin(angle)};
            sum += spectres[k] * tmp;
        }
        double v = std::round(sum.real() / N);
        samples[n] = (int16_t)std::max((double)INT16_MIN, std::min((double)INT16_MAX, v));
    }
    return samples;
}
