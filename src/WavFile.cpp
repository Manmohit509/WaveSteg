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

void WavFile::writeToFile(const std::string &outputPath) const
{
    std::ofstream file(outputPath, std::ios::binary);

    if (!file.is_open())
        throw WrittingError("Cannot open output file " + outputPath);
    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    file.close();
}