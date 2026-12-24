#include "hamming.h"
#include <iostream>
#include <vector>


int CeilDevide(const int divisible, const int divisor) {
    return (divisible + (divisor - 1)) / divisor;
}


int HammingCoder::CalculateTotalBits() const {
    int parity_bits = 1;
    while ((1 << parity_bits) < parity_bits + data_bits_ + 1) { ++parity_bits; }
    int total_bits = parity_bits + data_bits_;
    return total_bits;
}

int HammingCoder::CalculateParityBits() const {
    int parity_bits = 1;
    while ((1 << parity_bits) < parity_bits + data_bits_ + 1) { ++parity_bits; }
    return parity_bits;
}

HammingCoder::HammingCoder(int accuracy_bytes, bool is_extended) : 
data_bits_(accuracy_bytes * kBitsInByte), is_extended_(is_extended) {
    total_bits_ = CalculateTotalBits();
    parity_bits_ = CalculateParityBits();
}

bool HammingCoder::CoverBit(int parity_bit, int data_bit) const {
    return parity_bit & data_bit;
}

bool HammingCoder::IsParityBit(int position) const {
    return !(position & (position - 1));
}


std::vector<char> HammingCoder::TransfortToHammingCode(const std::vector<char>& block) const {
    int new_block_size = CeilDevide(total_bits_ + is_extended_, kBitsInByte);
    std::vector<char> hamming_code(new_block_size, 0);

    int data_bit_index = 0;

    for (int i = 1; i <= total_bits_; ++i) {
        if (IsParityBit(i)) continue;

        int block_byte = data_bit_index / kBitsInByte;
        int block_shift = kMaxShift_ - data_bit_index % kBitsInByte;
        bool bit_value = (block[block_byte] >> block_shift) & 1;

        int hamming_byte = (i - 1) / kBitsInByte;
        int hamming_shift = kMaxShift_ - (i - 1) % kBitsInByte;

        hamming_code[hamming_byte] |= (bit_value << hamming_shift);

        data_bit_index++;
    }
    return hamming_code; 
}


bool HammingCoder::GetTotalParity(const std::vector<char>& block) const {
    bool total_parity = 0; 
    for (int i = 0; i < total_bits_; ++i) {
        int curr_byte = i / kBitsInByte;
        int shft_bit = kMaxShift_ - i % kBitsInByte;
        total_parity ^= (block[curr_byte] >> shft_bit) & 1;
    }
    return total_parity;
}

std::vector<char> HammingCoder::EncodeBlock(const std::vector<char>& block) const {
    std::vector<char> encoded_block = TransfortToHammingCode(block);

    bool current_parity_bit = 0;
    for (int par_bit = 1; par_bit <= total_bits_; par_bit <<= 1) {
        current_parity_bit = 0;
        for (int bit = par_bit + 1; bit <= total_bits_; ++bit) {
            if (CoverBit(par_bit, bit)) {
                int shift_bits = kMaxShift_ - (bit - 1) % kBitsInByte;
                bool bit_value = (encoded_block[(bit - 1) / kBitsInByte] >> shift_bits) & 1;
                current_parity_bit ^= bit_value;
            }
        }
        int shift_bits = kMaxShift_ - (par_bit - 1) % kBitsInByte;
        encoded_block[(par_bit - 1) / kBitsInByte] |= current_parity_bit << shift_bits;
    }
    if (is_extended_) {
        bool total_parity = GetTotalParity(encoded_block);
        int shift_bit = kMaxShift_ - total_bits_ % kBitsInByte;
        encoded_block[total_bits_ / kBitsInByte] |=  total_parity << shift_bit;
    }
    return encoded_block;
}


std::vector<char> HammingCoder::GetDecodedBlock(const std::vector<char>& block) const {
    int data_bits_count = data_bits_;
    int data_bytes_count = data_bits_count / kBitsInByte + (data_bits_count % kBitsInByte != 0);
    std::vector<char> decoded_block(data_bytes_count, 0);

    int data_bit_index = 0;
    for (int i = 1; i <= total_bits_; ++i) {
        if (!IsParityBit(i)) {
            int block_byte = (i - 1) / kBitsInByte;
            int block_shift = kMaxShift_ - (i - 1) % kBitsInByte;
            bool bit_value = (block[block_byte] >> block_shift) & 1;

            int decoded_byte = data_bit_index / kBitsInByte;
            int decoded_shift = kMaxShift_ - data_bit_index % kBitsInByte;

            decoded_block[decoded_byte] |= (bit_value << decoded_shift);
            ++data_bit_index;
        }
    }
    return decoded_block;
}

std::vector<char> HammingCoder::GetFixedBlock(const std::vector<char>& block, int error_index) const {

    std::vector<char> fixed_block = block;
    int curr_byte = (error_index - 1) / kBitsInByte;
    int shift_bit = kMaxShift_ - (error_index - 1) % kBitsInByte;
    
    fixed_block[curr_byte] ^= (1 << shift_bit);
    
    return fixed_block;
}

int HammingCoder::CalculateSyndrome(const std::vector<char>& block) const {
    int syndrome = 0;

    for (int par_bit = 1; par_bit <= total_bits_; par_bit <<= 1) {
        bool current_parity_bit = 0;

        for (int bit = par_bit; bit <= total_bits_; ++bit) {
            if (CoverBit(par_bit, bit)) {
                int curr_byte = (bit - 1) / kBitsInByte;
                int shift_bits = kMaxShift_ - (bit - 1) % kBitsInByte;
                bool bit_value = (block[curr_byte] >> shift_bits) & 1;

                current_parity_bit ^= bit_value;
            }
        }
        
        if (current_parity_bit) {
            syndrome |= par_bit;
        }
    }
    return syndrome;
}


std::vector<char> HammingCoder::DecodeBlock(const std::vector<char>& block) const {
    if (is_extended_) {
        int extended_bit_pos = total_bits_;
        int extended_byte = extended_bit_pos / kBitsInByte;
        int extended_shift = kMaxShift_ - extended_bit_pos % kBitsInByte;
        bool additional_parity_bit = (block[extended_byte] >> extended_shift) & 1;
        
        bool calculated_parity = GetTotalParity(block);
        bool is_additional_parity_bit_ok = (additional_parity_bit == calculated_parity);

        int syndrome = CalculateSyndrome(block);
        if (syndrome == 0) {
            if (!is_additional_parity_bit_ok) {
                std::cout << "Error only in parity bit, data is intact\n";
            }
            return GetDecodedBlock(block);
        } else {
            if (is_additional_parity_bit_ok) {
                std::cout << "An even number of errors, impossible to fix\n";
                return GetDecodedBlock(block);
            }
            else {
                std::vector<char> fixed_block = GetFixedBlock(block, syndrome);
                int syndrome_of_fixed_block = CalculateSyndrome(fixed_block);

                if (syndrome_of_fixed_block == 0) {
                    std::cout << "There was an error in the data that has been fixed\n";
                    return GetDecodedBlock(fixed_block);
                } else {
                    std::cout << "More than 1 error found, correction impossible\n";
                    return GetDecodedBlock(block);
                }
            }
        }
    } else {
        int syndrome = CalculateSyndrome(block);
        if (syndrome == 0) { 
            return GetDecodedBlock(block); 
        } else {
            std::vector<char> fixed_block = GetFixedBlock(block, syndrome);
            int syndrome_of_fixed_block = CalculateSyndrome(fixed_block);

            if (syndrome_of_fixed_block == 0) {
                std::cout << "The data has been corrupted if there is a chance that it has been restored incorrectly\n";
                return GetDecodedBlock(fixed_block);
            } else {
                std::cout << "More than 1 error found, correction impossible\n";
                return GetDecodedBlock(block);
            }
        }
    }
}