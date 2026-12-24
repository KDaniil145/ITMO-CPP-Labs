#include "coder.h"
#include "hamming.h"
#include <cstddef>
#include <cstdint>
#include <istream>
#include <ostream>
#include <vector>



StreamEncoder::StreamEncoder(int data_bytes, bool extended) :
hamming_data_bytes_(data_bytes), hamming_extended_(extended), coder_(data_bytes, extended) {}


StreamEncoder::EncodingResult StreamEncoder::EncodeFileAndGetResult(std::istream& input_file, std::ostream& output_file) const {
    const int input_bytes = hamming_data_bytes_;
    const int output_bits = coder_.CalculateTotalBits() + hamming_extended_;
    const int output_bytes = CeilDevide(output_bits, kBitsInByte);

    EncodingResult result;
    std::vector<char> input_buffer(input_bytes, 0);
    std::vector<char> encoded_block(output_bytes, 0);

    while (input_file.read(input_buffer.data(), input_bytes)) {
        result.original_size += input_bytes;
        encoded_block = coder_.EncodeBlock(input_buffer);
        output_file.write(encoded_block.data(), output_bytes);
        result.encoded_size += output_bytes;
    }

    std::size_t bytes_read = input_file.gcount();

    if (bytes_read) {
        result.original_size += bytes_read;
        for (int i = bytes_read; i < input_bytes; ++i) {
            input_buffer[i] = 0;
        }

        encoded_block = coder_.EncodeBlock(input_buffer);
        output_file.write(encoded_block.data(), output_bytes);
        result.encoded_size += output_bytes;
    }
    return result;
}


StreamDecoder::StreamDecoder(int data_bytes, bool extended) : 
hamming_data_bytes_(data_bytes), hamming_extended_(extended), decoder_(data_bytes, extended) {}

void StreamDecoder::DecodeFile(std::istream& input_file, std::ostream& output_file,
                            uint32_t original_size) const {
    const int output_bytes = hamming_data_bytes_;
    const int input_bits = decoder_.CalculateTotalBits(); + hamming_extended_;
    const int input_bytes = CeilDevide(input_bits, kBitsInByte);

    std::vector<char> input_buffer(input_bytes);
    uint32_t total_decoded = 0;

    while (input_file.read(input_buffer.data(), input_bytes) && total_decoded < original_size) {
        std::vector<char> decoded_block = decoder_.DecodeBlock(input_buffer);

        uint32_t bytes_to_write = output_bytes;
        if (total_decoded + output_bytes > original_size) {
            bytes_to_write = original_size - total_decoded;
        }
        
        output_file.write(decoded_block.data(), bytes_to_write);
        total_decoded += bytes_to_write;
    }
}