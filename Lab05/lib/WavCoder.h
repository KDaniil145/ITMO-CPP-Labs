#pragma once
#include <cstdint>
#include <map>
#include <string>
#include <vector>



namespace wav {
struct WavMetadata {
    char riff[4] {};
    uint32_t file_size = 0;
    char wave[4] {};

    char fmt[4] {};
    uint32_t fmt_size = 0;
    uint16_t format = 0;
    uint16_t count_channels = 0;
    uint32_t sampling_rate = 0;
    uint32_t bytes_speed = 0;
    uint16_t block_size = 0;
    uint16_t bits_per_sample = 0;

    char data[4] {};
    uint32_t data_size = 0;
};

void WriteWavFile(const std::string& filename, const std::vector<double>& data);

void DownloadWavFile(std::string sample_path_, std::vector<double>& original_samples_);

std::map<std::string, double> GetNotesFrequencyMap();

} // namespace wav