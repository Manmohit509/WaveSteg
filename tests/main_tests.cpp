/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** Main test runner
*/

#include <iostream>

void testFFTEmptyVector();
void testFFTSingleElement();
void testFFTPowerOfTwo();
void testFFTNonPowerOfTwo();
void testInverseTransform();
void testParseValidFile();
void testParseInexistantFile();
void testWriteToFile();
void testWriteInvalidPath();

int main(void)
{
    std::cout << "===== Tests DFT =====" << std::endl;

    try {
        testFFTEmptyVector();
        testFFTSingleElement();
        testFFTPowerOfTwo();
        testFFTNonPowerOfTwo();
        testInverseTransform();

        std::cout << "\n===== Tests DFT réussis ! =====" << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "Erreur lors des tests DFT : " << e.what() << std::endl;
        return 1;
    }

    std::cout << "\n===== Tests WavFile =====" << std::endl;

    try {
        testParseValidFile();
        testParseInexistantFile();
        testWriteToFile();
        testWriteInvalidPath();

        std::cout << "\n===== Tests WavFile réussis ! =====" << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "Erreur lors des tests WavFile : " << e.what() << std::endl;
        return 1;
    }

    std::cout << "\n===== Tous les tests sont passés ! =====" << std::endl;
    return 0;
}
