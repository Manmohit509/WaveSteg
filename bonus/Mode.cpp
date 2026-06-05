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
#include <cctype>
#include <complex>

Mode::Mode() : MODES({
    {"--analyze", Mode::analyze},
    {"-a",        Mode::analyze},
    {"--cypher",  Mode::cypher},
    {"-c",        Mode::cypher},
    {"--decypher", Mode::decypher},
    {"-d",        Mode::decypher}
}) {}

std::vector<int> Mode::messageToBits(const std::string &message)
{
    std::vector<int> bits;

    for (unsigned char c : message + '\0') {
        c = std::toupper(c);
        for (int b = 7; b >= 0; --b)
            bits.push_back((c >> b) & 1);
    }
    return bits;
}

// on encode ici le segment 0 et ensuite on prend un delta de la diff du seg  et on l ajoute a tout les segment afin de pas avoir de coupure de bip
std::vector<int16_t> Mode::encodePhase(const std::vector<int16_t> &samples,
    const std::vector<int> &bits)
{
    DFT dft;
    int K = (int)samples.size() / N_SEG;

    if (K == 0)
        throw ParsingError("Audio file too small to hide a message");
    if ((int)bits.size() >= N_SEG / 2)
        throw ParsingError("Message too long for this audio file");

    std::vector<std::vector<double>> mag(K, std::vector<double>(N_SEG));
    std::vector<std::vector<double>> phase(K, std::vector<double>(N_SEG));
    // on recupere nos magnitude et phase en different segment de taille N_SEG
    for (int k = 0; k < K; ++k) {
        std::vector<int16_t> seg(samples.begin() + k * N_SEG,
            samples.begin() + (k + 1) * N_SEG);
        std::vector<std::complex<double>> spec = dft.compute(seg);
        for (int w = 0; w < N_SEG; ++w) {
            mag[k][w] = std::abs(spec[w]);
            phase[k][w] = std::arg(spec[w]);
        }
    }
    // on a la magnitude et la phase des segment.
    // on ne modifie que le 1 ere phase
    std::vector<double> newPhase0 = phase[0];
    for (std::size_t i = 0; i < bits.size(); ++i) {
        int w = (N_SEG / 2 - 1) - (int)i;
        newPhase0[w] = bits[i] == 0 ? M_PI / 2.0 : -M_PI / 2.0;
        newPhase0[N_SEG - w] = -newPhase0[w];
    }
    // on trouve ici le delta
    std::vector<double> delta(N_SEG, 0.0);
    for (int w = 0; w < N_SEG; ++w)
        delta[w] = newPhase0[w] - phase[0][w];

    // on aplique ce delta sut tout les  les bloque et on refait idf pour avoir la sample
    std::vector<int16_t> out(samples);
    for (int k = 0; k < K; ++k) {
        std::vector<std::complex<double>> spec(N_SEG);
        for (int w = 0; w < N_SEG; ++w)
            spec[w] = std::polar(mag[k][w], phase[k][w] + delta[w]);
        std::vector<int16_t> seg = dft.inverse(spec);
        for (int w = 0; w < N_SEG; ++w)
            out[k * N_SEG + w] = seg[w];
    }
    return out;
}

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
    std::vector<std::pair<double, double>> freqs;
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

int Mode::cypher(int ac, char **av)
{
    if (ac != 5)
        throw ParsingError("Usage: --cypher IN_FILE OUT_FILE MESSAGE");

    WavFile wav;
    wav.parseHeader(av[2]);

    wav.setSamples(encodePhase(wav.getSamples(), messageToBits(av[4])));
    wav.writeToFile(av[3]);
    return 0;
}

// on decode ici le premier segment pour extraire le message encode dans sa phase
std::string Mode::decodePhase(const std::vector<int16_t> &samples)
{
    DFT dft;

    if ((int)samples.size() < N_SEG)
        throw ParsingError("Audio file too small to contain a message");

    // on extrait le premier segment et on calcule sa DFT pour récuperer la phase
    std::vector<int16_t> seg(samples.begin(), samples.begin() + N_SEG);
    std::vector<std::complex<double>> spec = dft.compute(seg);

    // on parcourt la phase et on extrait les bits du message
    std::string message;
    int byte = 0;
    int count = 0;
    for (int w = N_SEG / 2 - 1; w >= 1; --w) {
        // on extrait chaque bit en vérifiant le signe de la phase
        int bit = std::arg(spec[w]) > 0.0 ? 0 : 1;
        byte = (byte << 1) | bit;
        // quand on a accumulé 8 bits, on reconstruit un caractère
        if (++count == 8) {
            if (byte == 0)
                return message;
            message.push_back((char)byte);
            byte = 0;
            count = 0;
        }
    }
    return message;
}


int Mode::decypher(int ac, char **av)
{
    if (ac != 3)
        throw ParsingError("Usage: --decypher IN_FILE");

    WavFile wav;
    wav.parseHeader(av[2]);

    std::cout << decodePhase(wav.getSamples()) << std::endl;
    return 0;
}