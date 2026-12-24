#include "WavCoder.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <map>
#include <string>
#include <vector>

namespace {

uint16_t DeserUInt16T(const std::vector<char>& bytes, std::size_t& index) {
    uint16_t value = 0;
    for (int i = 0; i < sizeof(uint16_t); ++i) {
        value |= (static_cast<uint16_t>(static_cast<uint8_t>(bytes[index])) << (i * 8));
        ++index;
    }
    return value;
}  

uint32_t DeserUInt32T(const std::vector<char>& bytes, std::size_t& index) {
    uint32_t value = 0;
    for (int i = 0; i < sizeof(uint32_t); ++i) {
        value |= (static_cast<uint32_t>(static_cast<uint8_t>(bytes[index])) << (i * 8));
        ++index;
    }
    return value;
}

int16_t DeserInt16T(const std::vector<char>& bytes, std::size_t& index) {
    int16_t value = 0;
    for (std::size_t i = 0; i < sizeof(int16_t); ++i) {
        value |= static_cast<int16_t>(
            static_cast<uint8_t>(bytes[index])
        ) << (i * 8);
        ++index;
    }
    return value;
}

void DeserChar(const std::vector<char>& bytes, char* result, std::size_t& index, std::size_t size) {
    for (std::size_t i = 0; i < size; ++i) {
        result[i] = bytes[index];
        ++index;
    }
}

wav::WavMetadata DeserializeHeader(const std::vector<char>& bytes) {
    wav::WavMetadata header{};
    std::size_t index = 0;

    DeserChar(bytes, header.riff, index, 4);
    header.file_size = DeserUInt32T(bytes, index);
    DeserChar(bytes, header.wave, index, 4);
    
    DeserChar(bytes, header.fmt, index, 4);
    header.fmt_size = DeserUInt32T(bytes, index);
    header.format = DeserUInt16T(bytes, index);
    header.count_channels = DeserUInt16T(bytes, index);
    header.sampling_rate = DeserUInt32T(bytes, index);
    header.bytes_speed = DeserUInt32T(bytes, index);
    header.block_size = DeserUInt16T(bytes, index);
    header.bits_per_sample = DeserUInt16T(bytes, index);

    DeserChar(bytes, header.data, index, 4);
    header.data_size = DeserUInt32T(bytes, index);
    
    return header;
}



void SerUInt16T(std::vector<char>& bytes, uint16_t value) {
    for (std::size_t i = 0; i < sizeof(uint16_t); ++i) {
        bytes.push_back(static_cast<char>((value >> (i * 8)) & 0xFF));
    }
}

void SerUInt32T(std::vector<char>& bytes, uint32_t value) {
    for (std::size_t i = 0; i < sizeof(uint32_t); ++i) {
        bytes.push_back(static_cast<char>((value >> (i * 8)) & 0xFF));
    }
}

void SerInt16T(std::vector<char>& bytes, int16_t value) {
    for (std::size_t i = 0; i < sizeof(int16_t); ++i) {
        bytes.push_back(static_cast<char>((value >> (i * 8)) & 0xFF));
    }
}

void SerChar(std::vector<char>& bytes,
             const char* data,
             std::size_t size) {
    for (std::size_t i = 0; i < size; ++i) {
        bytes.push_back(data[i]);
    }
}

std::vector<char> SerializeHeader(const wav::WavMetadata& header) {
    std::vector<char> bytes;
    bytes.reserve(sizeof(wav::WavMetadata));

    SerChar(bytes, header.riff, 4);
    SerUInt32T(bytes, header.file_size);
    SerChar(bytes, header.wave, 4);

    SerChar(bytes, header.fmt, 4);
    SerUInt32T(bytes, header.fmt_size);
    SerUInt16T(bytes, header.format);
    SerUInt16T(bytes, header.count_channels);
    SerUInt32T(bytes, header.sampling_rate);
    SerUInt32T(bytes, header.bytes_speed);
    SerUInt16T(bytes, header.block_size);
    SerUInt16T(bytes, header.bits_per_sample);

    SerChar(bytes, header.data, 4);
    SerUInt32T(bytes, header.data_size);

    return bytes;
}


bool IsCorrectMetadata(const wav::WavMetadata& header) {
    if (strncmp(header.riff, "RIFF", 4) != 0) {
        std::cerr << "Incorrect RIFF\n";
        return false;
    }
    if (strncmp(header.wave, "WAVE", 4) != 0) {
        std::cerr << "Incorrect WAVE\n";
        return false;
    }
    if (strncmp(header.fmt, "fmt ", 4) != 0) {
        std::cerr << "Incorrect fmt\n";
        return false;
    }
    if (strncmp(header.data, "data", 4) != 0) {
        std::cerr << "Incorrect data\n";
        return false;
    }
    if (header.format != 1) {
        std::cerr << "Incorrect format\n";
        return false;
    }
    if (header.fmt_size != 16) {
        std::cerr << "Incorrect fmt size\n";
        return false;
    }
    if (header.count_channels != 1) {
        std::cerr << "Incorrect count channels\n";
        return false;
    }
    if (header.sampling_rate != 44100) {
        std::cerr << "Incorrect sampling rate\n";
        return false;
    }
    if (header.bits_per_sample != 16) {
        std::cerr << "Incorrect bits per sample\n";
        return false;
    }
    if (header.block_size != 2) {
        std::cerr << "Incorrect block size\n";
        return false;
    }
    if (header.bytes_speed != 88200) {
        std::cerr << "Incorrect bytes speed\n";
        return false;
    }
    return true;
}

} // anonimous namespace for (de)serealize



void wav::WriteWavFile(const std::string& file_path,
                       const std::vector<double>& data) {
    std::ofstream wav_file(file_path, std::ios::binary);
    if (!wav_file) {
        std::cerr << "Can't open wav-file\n";
        return;
    }
    const std::size_t wav_header_size = 44;

    WavMetadata header{};

    std::memcpy(header.riff, "RIFF", 4);
    std::memcpy(header.wave, "WAVE", 4);
    std::memcpy(header.fmt,  "fmt ", 4);
    std::memcpy(header.data, "data", 4);

    header.fmt_size = 16;
    header.format = 1;
    header.count_channels = 1;
    header.sampling_rate = 44100;
    header.bits_per_sample = 16;

    header.block_size  = header.count_channels * header.bits_per_sample / 8;
    header.bytes_speed = header.sampling_rate * header.block_size;

    header.data_size = static_cast<uint32_t>(data.size()) * header.block_size;
    header.file_size = wav_header_size + header.data_size - 8;

    std::vector<char> header_bytes = SerializeHeader(header);
    wav_file.write(header_bytes.data(), header_bytes.size());

    const double max_value = static_cast<double>((1 << (header.bits_per_sample - 1)) - 1);

    std::vector<char> data_bytes;
    data_bytes.reserve(header.data_size);

    for (std::size_t i = 0; i < data.size(); ++i) {
        int16_t int_sample = static_cast<int16_t>(data[i] * max_value);
        SerInt16T(data_bytes, int_sample);
    }

    wav_file.write(data_bytes.data(), data_bytes.size());
}


void wav::DownloadWavFile(std::string sample_path_, std::vector<double>& original_samples_) {
    std::ifstream sample_file(sample_path_, std::ios::binary);

    if (!sample_file) {
        std::cerr << "Can't open sample file: " << sample_path_ << '\n';
        return;
    } 

    const std::size_t wav_header_size = 44;

    std::vector<char> buffer(wav_header_size);

    sample_file.read(buffer.data(), wav_header_size);
    if (sample_file.gcount() != buffer.size()) {
        std::cerr << "Can't read WAV header\n";
        return;
    }

    WavMetadata header = DeserializeHeader(buffer);

    if (!IsCorrectMetadata(header)) {
        std::cerr << "Incorrect WAV header\n";
        return;
    }


    std::vector<char> raw_data(header.data_size);
    sample_file.read(raw_data.data(), header.data_size);
    if (sample_file.gcount() != header.data_size) {
        std::cerr << "Can't read WAV data\n";
    }

    std::vector<int16_t> data(header.data_size / header.block_size);
    std::size_t index = 0;
    for (std::size_t i = 0; i < data.size(); ++i) {
        data[i] = DeserInt16T(raw_data, index);
    }

    original_samples_.resize(data.size());

    const double max_number = static_cast<double>(1 << (header.bits_per_sample - 1));
    for (std::size_t i = 0; i < data.size(); ++i) {
        original_samples_[i] = data[i] / max_number;
    }

}


std::map<std::string, double> wav::GetNotesFrequencyMap() {
    std::ifstream file("../notes.txt", std::ios::in);
    if (!file) {
        std::cerr << "notes.txt file not open\n";
        return {};
    }
    std::map<std::string, double> frequencies_map;
    std::string line = "";

    while (std::getline(file, line)) {
        std::istringstream stream(line);

        std::string pitch = "";
        double freq = 0.0;

        if (stream >> pitch >> freq) {
            frequencies_map[pitch] = freq;
        }
        
    }
    return frequencies_map;
}