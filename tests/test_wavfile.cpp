/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** Test WavFile
*/

#include <criterion/criterion.h>
#include "../include/WavFile.hpp"
#include "../include/Errors.hpp"
#include <iostream>
#include <fstream>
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

Test(WavFile, parse_valid_file)
{
    createTestWavFile("test_valid.wav");
    WavFile wavFile;

    try {
        wavFile.parseHeader("test_valid.wav");
        cr_assert(true, "Header parsed successfully");
    } catch (const std::exception &e) {
        cr_assert(false, "Should not throw exception: %s", e.what());
    }
}

Test(WavFile, parse_inexistant_file)
{
    WavFile wavFile;

    try {
        wavFile.parseHeader("fichier_inexistant.wav");
        cr_assert(false, "Should throw ParsingError");
    } catch (const ParsingError &) {
        cr_assert(true, "ParsingError thrown as expected");
    } catch (const std::exception &e) {
        cr_assert(false, "Should throw ParsingError, not: %s", e.what());
    }
}

Test(WavFile, write_invalid_path)
{
    createTestWavFile("test_read2.wav");
    WavFile wavFile;
    wavFile.parseHeader("test_read2.wav");

    cr_assert_throw(wavFile.writeToFile("/inexistant/path/output.wav"), WrittingError);
}
