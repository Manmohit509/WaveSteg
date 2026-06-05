/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** WavFile
*/

#include "WavFile.hpp"
#include "Errors.hpp"
#include <fstream>
#include <iostream>
#include <cstring>

void WavFile::parseHeader(const std::string &filePath)
{
    std::ifstream file(filePath, std::ios::binary);

    if (!file.is_open())
        throw ParsingError("Cannot open input file " + filePath);
    file.read(reinterpret_cast<char*>(&header), sizeof(header));
    if (file.gcount() != sizeof(header))
        throw ParsingError("Invalid WAV file: header missing values");
    if (std::memcmp(header.RIFF, "RIFF", 4) != 0 ||
        std::memcmp(header.WAVE, "WAVE", 4) != 0 ||
        std::memcmp(header.fmt, "fmt ", 4) != 0)
        throw ParsingError("Invalid WAV file: bad header");

    samples.resize(header.Subchunk2Size / sizeof(int16_t));
    file.read(reinterpret_cast<char*>(samples.data()), header.Subchunk2Size);
    if (file.gcount() != header.Subchunk2Size)
        throw ParsingError("Invalid WAV file");

    file.close();
}

void WavFile::writeToFile(const std::string &outputPath) const
{
    std::ofstream file(outputPath, std::ios::binary);

    if (!file.is_open())
        throw WrittingError("Cannot open output file " + outputPath);
    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    file.write(reinterpret_cast<const char*>(samples.data()), samples.size() * sizeof(int16_t));
    file.close();
}