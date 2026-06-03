/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** Test WavFile
*/

#include "../include/WavFile.hpp"
#include "../include/Errors.hpp"
#include <iostream>
#include <fstream>
#include <cassert>
#include <cstring>

void createTestWavFile(const std::string &filename)
{
    WavFileHeader header = {};

    std::memcpy(header.RIFF, "RIFF", 4);
    header.ChunkSize = 36 + 1024;
    std::memcpy(header.WAVE, "WAVE", 4);
    std::memcpy(header.fmt, "fmt ", 4);
    header.Subchunk1Size = 16;
    header.AudioFormat = 1;
    header.NumChannels = 2;
    header.SamplesPerSec = 44100;
    header.bytesPerSec = 176400;
    header.blockAlign = 4;
    header.bitsPerSample = 16;
    std::memcpy(header.Subchunk2ID, "data", 4);
    header.Subchunk2Size = 1024;

    std::ofstream file(filename, std::ios::binary);
    file.write(reinterpret_cast<char*>(&header), sizeof(header));
    file.close();
}

void testParseValidFile()
{
    std::cout << "Test 1 : Parsing d'un fichier WAV valide" << std::endl;
    createTestWavFile("test_valid.wav");
    WavFile wavFile;

    try {
        wavFile.parseHeader("test_valid.wav");
        std::cout << "Header parsé avec succès" << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
    }
}

void testParseInexistantFile()
{
    std::cout << "\nTest 2 : Parsing d'un fichier inexistant" << std::endl;
    WavFile wavFile;

    try {
        wavFile.parseHeader("fichier_inexistant.wav");
        std::cerr << "Devrait lever une exception" << std::endl;
    } catch (const ParsingError &e) {
        std::cout << "Exception correctement levée : " << e.what() << std::endl;
    }
}

void testWriteToFile()
{
    std::cout << "\nTest 3 : Écriture dans un fichier." << std::endl;
    createTestWavFile("test_read.wav");
    WavFile wavFile;
    wavFile.parseHeader("test_read.wav");

    try {
        wavFile.writeToFile("test_output.wav");
        std::cout << "Fichier écrit avec succès" << std::endl;

        std::ifstream file1("test_read.wav", std::ios::binary);
        std::ifstream file2("test_output.wav", std::ios::binary);
        std::string content1((std::istreambuf_iterator<char>(file1)),
        std::istreambuf_iterator<char>());
        std::string content2((std::istreambuf_iterator<char>(file2)),
        std::istreambuf_iterator<char>());

        if (content1 == content2)
            std::cout << "Les fichiers sont identiques" << std::endl;
        else
            std::cerr << "Les fichiers diffèrent" << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
    }
}

void testWriteInvalidPath()
{
    std::cout << "\nTest 4 : Écriture dans un répertoire inexistant" << std::endl;
    createTestWavFile("test_read2.wav");
    WavFile wavFile;
    wavFile.parseHeader("test_read2.wav");

    try {
        wavFile.writeToFile("/inexistant/path/output.wav");
        std::cerr << "Devrait lever une exception" << std::endl;
    } catch (const WrittingError &e) {
        std::cout << "Exception correctement levée : " << e.what() << std::endl;
    }
}

int main()
{
    std::cout << "=== Tests WavFile ===" << std::endl;

    testParseValidFile();
    testParseInexistantFile();
    testWriteToFile();
    testWriteInvalidPath();

    std::cout << "\n=== Tests terminés ===" << std::endl;
    return 0;
}
