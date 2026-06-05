/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** WavFile
*/

#ifndef WAVFILE_HPP
#define WAVFILE_HPP

#include <string>
#include <vector>
#include <cstdint>

struct WavFileHeader {
    uint8_t RIFF[4];
    uint32_t ChunkSize;
    uint8_t WAVE[4];
    uint8_t fmt[4];
    uint32_t Subchunk1Size;
    uint16_t AudioFormat;
    uint16_t NumChannels;
    uint32_t SamplesPerSec;
    uint32_t bytesPerSec;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
    uint8_t Subchunk2ID[4];
    uint32_t Subchunk2Size;
};

class WavFile {
public:
    WavFile() = default;
    ~WavFile() = default;

    void parseHeader(const std::string &filePath);
    void writeToFile(const std::string &outputPath) const;

    const WavFileHeader &getHeader() const { return header; }
    const std::vector<int16_t> &getSamples() const { return samples; }
    void setSamples(const std::vector<int16_t> &newSamples) { samples = newSamples; }

private:
    WavFileHeader header;
    std::vector<int16_t> samples;
};

#endif /* WAVFILE_HPP */