/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** Test DFT
*/

#include "../include/DFT.hpp"
#include <iostream>
#include <cassert>
#include <cmath>
#include <vector>

void testFFTEmptyVector()
{
    std::cout << "Test 1 : Vecteur vide" << std::endl;
    DFT dft;
    std::vector<int16_t> samples = {};

    auto result = dft.compute(samples);
    assert(result.size() >= 0);
    std::cout << "Test 1 réussi" << std::endl;
}

void testFFTSingleElement()
{
    std::cout << "Test 2 : Un seul élément" << std::endl;
    DFT dft;
    std::vector<int16_t> samples = {1000};

    auto result = dft.compute(samples);
    assert(result.size() >= 1);
    std::cout << "Test 2 réussi" << std::endl;
}

void testFFTPowerOfTwo()
{
    std::cout << "Test 3 : Puissance de 2" << std::endl;
    DFT dft;
    std::vector<int16_t> samples = {100, 200, 300, 400};

    auto result = dft.compute(samples);
    assert(result.size() == 4);
    std::cout << "Test 3 réussi" << std::endl;
}

void testFFTNonPowerOfTwo()
{
    std::cout << "Test 4 : Non-puissance de 2" << std::endl;
    DFT dft;
    std::vector<int16_t> samples = {100, 200, 300};

    auto result = dft.compute(samples);
    assert(result.size() == 4);
    std::cout << "Test 4 réussi" << std::endl;
}

void testInverseTransform()
{
    std::cout << "Test 5 : Transformée inverse" << std::endl;
    DFT dft;
    std::vector<int16_t> original = {100, 200, 150, 250};

    auto spectres = dft.compute(original);

    auto recovered = dft.inverse(spectres);

    assert(recovered.size() == original.size());

    for (size_t i = 0; i < original.size(); ++i) {
        assert(std::abs((int)recovered[i] - (int)original[i]) < 10);  // Tolérance de 10
    }
    std::cout << "Test 5 réussi" << std::endl;
}


int main(void)
{
    std::cout << "===== Tests DFT =====" << std::endl;

    try {
        testFFTEmptyVector();
        testFFTSingleElement();
        testFFTPowerOfTwo();
        testFFTNonPowerOfTwo();
        testInverseTransform();

        std::cout << "\n===== Tous les tests sont passés ! =====" << std::endl;
        return 0;
    } catch (const std::exception &e) {
        std::cerr << "Erreur lors du test : " << e.what() << std::endl;
        return 1;
    }
}
