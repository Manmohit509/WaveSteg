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

int DFT::nearPower2(int n)
{
    int p = 1;

    while (p < n)
        p <<= 1;
    return p;
}

void DFT::fft(std::vector<std::complex<double>> &a, bool invert)
{
    int N = a.size();

    if (N <= 1)
        return;

    std::vector<std::complex<double>> even(N / 2);
    std::vector<std::complex<double>> odd(N / 2);
    for (int i = 0; i < N / 2; ++i) {
        even[i] = a[2 * i];
        odd[i] = a[2 * i + 1];
    }

    fft(even, invert);
    fft(odd, invert);

    double sign = invert ? 1.0 : -1.0;
    for (int k = 0; k < N / 2; ++k) {
        double angle = sign * 2.0 * M_PI * k / N;
        std::complex<double> tw = {std::cos(angle), std::sin(angle)};
        std::complex<double> t = tw * odd[k];
        a[k] = even[k] + t;
        a[k + N / 2] = even[k] - t;
    }
}

std::vector<std::complex<double>> DFT::compute(const std::vector<int16_t> &samples)
{
    int N = nearPower2((int)samples.size());
    std::vector<std::complex<double>> a(N);

    for (std::size_t i = 0; i < samples.size(); ++i)
        a[i] = (double)samples[i];

    fft(a, false);
    return a;
}

std::vector<int16_t> DFT::inverse(const std::vector<std::complex<double>> &spectres)
{
    std::vector<std::complex<double>> a = spectres;
    int N = a.size();
    std::vector<int16_t> samples(N);

    fft(a, true);
    for (int n = 0; n < N; ++n) {
        double v = std::round(a[n].real() / N);
        samples[n] = (int16_t)std::max((double)INT16_MIN, std::min((double)INT16_MAX, v));
    }
    return samples;
}
