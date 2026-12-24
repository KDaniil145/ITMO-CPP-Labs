#pragma once
#include <cstddef>
#include <vector>

const std::size_t kBitsInByte = 8;

int CeilDevide(const int divisible, const int divisor) ;

class HammingCoder {
private:
    int total_bits_;
    int data_bits_;
    int parity_bits_;
    bool is_extended_;
    
    const std::size_t kMaxShift_ = 7;

    bool CoverBit(int parity_bit, int data_bit) const ;
    bool IsParityBit(int position) const ;

    std::vector<char> TransfortToHammingCode(const std::vector<char>& block) const ;

    bool GetTotalParity(const std::vector<char>& block) const ;

    std::vector<char> GetDecodedBlock(const std::vector<char>& block) const ;
    std::vector<char> GetFixedBlock(const std::vector<char>& block, int error_index) const ;
    
    int CalculateSyndrome(const std::vector<char>& block) const ;

public:
    HammingCoder(int accuracy_bytes, bool is_extended);

    int CalculateTotalBits() const ;
    
    int CalculateParityBits() const ;

    std::vector<char> EncodeBlock(const std::vector<char>& block) const ;
    
    std::vector<char> DecodeBlock(const std::vector<char>& block) const ; 
};