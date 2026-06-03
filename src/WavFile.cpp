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

void WavFile::parseHeader(const std::string &filePath)
{
    std::ifstream file(filePath, std::ios::binary);

    if (!file.is_open())
        throw ParsingError("Cannot open input file " + filePath);
    file.read(reinterpret_cast<char*>(&header), sizeof(header));
    file.close();
}

void WavFile::writeToFile(const std::string &outputPath) const
{
    std::ofstream file(outputPath, std::ios::binary);

    if (!file.is_open())
        throw WrittingError("Cannot open output file " + outputPath);
    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    file.close();
}