#pragma once
#include "hamming.h"
#include <cstdint>
#include <fstream>


class StreamEncoder {
private:
    int hamming_data_bytes_;
    bool hamming_extended_;
    HammingCoder coder_;

public:
    struct EncodingResult {
        uint64_t original_size = 0;
        uint64_t encoded_size = 0;
    };

    StreamEncoder(int data_bytes, bool extended);

    EncodingResult EncodeFileAndGetResult(std::istream& input_file, std::ostream& output_file) const ;
};


class StreamDecoder {
private:
    int hamming_data_bytes_;
    bool hamming_extended_;
    HammingCoder decoder_;
public:
    StreamDecoder(int data_bytes, bool extended);

    void DecodeFile(std::istream& input_file, std::ostream& output_file, uint32_t original_size) const ;
};



