#pragma once
#include <cinttypes>
#include <cmath>
#include <cstdint>
#include <iostream>

const int kStructByteSize = 254;
const int kStructBitSize = 2025;
const int kByteBase = 256;
const int kMaxByte = 255;
const int kByteSize = 8;


struct Int2025T {
    uint8_t value[kStructByteSize];
};

Int2025T Abs(const Int2025T& lhs);

void ChangeSignBit(Int2025T& number);

bool HaveSameSignByte(const Int2025T& lhs, const Int2025T& rhs);

void FillOnes(Int2025T& number);

static_assert(sizeof(Int2025T) <= 254,  "Size of Int2025T must be no higher than 254 bytes");

Int2025T FromInt(const int32_t i);

Int2025T FromString(const char* buff);

Int2025T operator+(const Int2025T& lhs, const Int2025T& rhs);

Int2025T operator-(const Int2025T& lhs);

Int2025T operator-(const Int2025T& lhs, const Int2025T& rhs);

Int2025T operator*(const Int2025T& lhs, const Int2025T& rhs);

Int2025T operator/(const Int2025T& lhs, const Int2025T& rhs);

bool operator==(const Int2025T& lhs, const Int2025T& rhs);

bool operator>(const Int2025T& lhs, const Int2025T& rhs);

bool operator<(const Int2025T& lhs, const Int2025T& rhs);

bool operator>=(const Int2025T& lhs, const Int2025T& rhs);

bool operator<=(const Int2025T& lhs, const Int2025T& rhs);

bool operator!=(const Int2025T& lhs, const Int2025T& rhs);

Int2025T operator<<(const Int2025T& value, const int& shift);

Int2025T operator>>(const Int2025T& value, const int& shift);

Int2025T& operator+=(Int2025T& lhs, const Int2025T& rhs);

Int2025T& operator-=(Int2025T& lhs, const Int2025T& rhs);

Int2025T& operator*=(Int2025T& lhs, const Int2025T& rhs);

Int2025T& operator/=(Int2025T& lhs, const Int2025T& rhs);

Int2025T& operator<<=(Int2025T& lhs, const int& shift);

Int2025T& operator>>=(Int2025T& lhs, const int& shift);

std::ostream& operator<<(std::ostream& stream, const Int2025T& value);