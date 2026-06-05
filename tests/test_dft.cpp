/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** Test DFT
*/

#include <criterion/criterion.h>
#include "../include/DFT.hpp"
#include <cmath>
#include <vector>

Test(DFT, empty_vector)
{
    DFT dft;
    std::vector<int16_t> samples = {};

    auto result = dft.compute(samples);
    cr_assert(result.size() >= 0, "Empty vector should return size >= 0");
}

Test(DFT, single_element)
{
    DFT dft;
    std::vector<int16_t> samples = {1000};

    auto result = dft.compute(samples);
    cr_assert(result.size() >= 1, "Single element should return size >= 1");
}

Test(DFT, power_of_two)
{
    DFT dft;
    std::vector<int16_t> samples = {100, 200, 300, 400};

    auto result = dft.compute(samples);
    cr_assert_eq(result.size(), 4, "Power of 2 vector should return size 4");
}

Test(DFT, non_power_of_two)
{
    DFT dft;
    std::vector<int16_t> samples = {100, 200, 300};

    auto result = dft.compute(samples);
    cr_assert_eq(result.size(), 4, "Non-power of 2 vector should be padded to size 4");
}

Test(DFT, inverse_transform)
{
    DFT dft;
    std::vector<int16_t> original = {100, 200, 150, 250};

    auto spectres = dft.compute(original);
    auto recovered = dft.inverse(spectres);

    cr_assert_eq(recovered.size(), original.size(), "Recovered vector size should match original");
}
