#include "number.h"


Int2025T Abs(const Int2025T& lhs) {
    if (lhs.value[kStructByteSize - 1] & 1) {
        return -lhs;
    }
    return lhs;
}

void ChangeSignBit(Int2025T& number) {
    number.value[kStructByteSize - 1] = number.value[kStructByteSize - 1] & 1;
}

bool HaveSameSignByte(const Int2025T& lhs, const Int2025T& rhs) {
    return (lhs.value[kStructByteSize - 1] & 1) == (rhs.value[kStructByteSize - 1] & 1);
}

void FillOnes(Int2025T& number) {
    for (int i = 0; i < kStructByteSize - 1; ++i) {
        number.value[i] = kMaxByte;
    }
    number.value[kStructByteSize - 1] = 1;
}

Int2025T FromInt(const int32_t i) {

    Int2025T result;
    if (i < 0) {
        FillOnes(result);
    } else {
        for (int i = 0; i < kStructByteSize; ++i) {
            result.value[i] = 0;
        }
    }

    for (int k = 0; k < sizeof(int); ++k) {
        int byte = i >> kByteSize * k;
        result.value[k] = byte & 0xFF;
    }

    return result;
}

Int2025T FromString(const char* buff) {
    
    Int2025T result = FromInt(0);
    
    if (buff == nullptr) {
        return result;
    }
    
    while (*buff == ' ') { ++buff; }
    
    bool is_negative = false;
    if (*buff == '-') { 
        is_negative = true;
        ++buff;
    } else if (*buff == '+') {
        ++buff;
    }

    while ('0' <= *buff && *buff <= '9') {
        result *= FromInt(10);
        result += FromInt(*buff - '0');
        ++buff;
    }

    if (is_negative) {
        return -result;
    } else {
        return result;
    }
}

Int2025T operator+(const Int2025T& lhs, const Int2025T& rhs) {
    Int2025T result = FromInt(0);
    int remain = 0;

    for (int i = 0; i < kStructByteSize; ++i) {
        int byte_value = lhs.value[i] + rhs.value[i] + remain;
        result.value[i] = byte_value % kByteBase;
        remain = byte_value / kByteBase;
    }

    ChangeSignBit(result);
    return result;
}

Int2025T operator-(const Int2025T& lhs) {
    Int2025T negative = FromInt(0);
    int remain = 0;

    int byte_value = kMaxByte - lhs.value[0] + 1;
    negative.value[0] = byte_value % kByteBase;
    remain = byte_value / kByteBase;

    for (int i = 1; i < kStructByteSize; ++i) {
        byte_value = kMaxByte - lhs.value[i] + remain;
        negative.value[i] = byte_value % kByteBase;
        remain = byte_value / kByteBase;
    }

    ChangeSignBit(negative);
    return negative;
}

Int2025T operator-(const Int2025T& lhs, const Int2025T& rhs) {
    return (lhs + -rhs);
}


Int2025T operator*(const Int2025T& lhs, const Int2025T& rhs) {
    Int2025T result = FromInt(0);

    for (int i = 0; i < kStructBitSize; ++i) {
        if (((rhs.value[i / kByteSize] >> (i % kByteSize)) & 1) == 1) {
            result = result + (lhs << i);
        }
    }

    ChangeSignBit(result);
    return result;
}

Int2025T operator/(const Int2025T& lhs, const Int2025T& rhs) {

    Int2025T result = FromInt(0);
    if (rhs == FromInt(0)) {
        return result;
    }

    
    Int2025T pos_lhs = Abs(lhs);
    Int2025T devisor = Abs(rhs);
    Int2025T devisible = FromInt(0);

    for (int i = kStructBitSize - 1; i >= 0; --i) {
        devisible <<= 1;
        
        int current_byte = i / kByteSize;
        int shift_bit = i % kByteSize;
        if (pos_lhs.value[current_byte] & (1 << shift_bit)) {
            devisible.value[0] |= 1;
        }
        
        result <<= 1;
        if (devisible >= devisor) {
            devisible -= devisor;
            result.value[0] |= 1;
        }
    }

    bool is_negative_result = !HaveSameSignByte(lhs, rhs);

    if (is_negative_result) {
        return -result;
    } else {
        return result;
    }

}

bool operator==(const Int2025T& lhs, const Int2025T& rhs) {
    for (int i = 0; i < kStructByteSize - 1; ++i) {
        if (lhs.value[i] != rhs.value[i]) {
            return false;
        }
    }
    bool last_byte_identity = HaveSameSignByte(lhs, rhs);
    return last_byte_identity;
}

bool operator!=(const Int2025T& lhs, const Int2025T& rhs) {
    return !(lhs == rhs);
}

bool operator>(const Int2025T& lhs, const Int2025T& rhs) {
    if ((lhs.value[kStructByteSize - 1] & 1) > (rhs.value[kStructByteSize - 1] & 1)) {
        return false;
    } else if ((lhs.value[kStructByteSize - 1] & 1) < (rhs.value[kStructByteSize - 1] & 1)) {
        return true;
    }
    
    for (int i = kStructByteSize - 2; i >= 0; --i) {
        if (lhs.value[i] > rhs.value[i]) {
            return true;
        } else if (lhs.value[i] < rhs.value[i]) {
            return false;
        }
    }
    return false;
}

bool operator<(const Int2025T& lhs, const Int2025T& rhs) {
    if ((lhs.value[kStructByteSize - 1] & 1) > (rhs.value[kStructByteSize - 1] & 1)) {
        return true;
    } else if ((lhs.value[kStructByteSize - 1] & 1) < (rhs.value[kStructByteSize - 1] & 1)) {
        return false;
    }

    for (int i = kStructByteSize - 2; i >= 0; --i) {
        if (lhs.value[i] > rhs.value[i]) {
            return false;
        } else if (lhs.value[i] < rhs.value[i]) {
            return true;
        }
    }
    return false;
}

bool operator>=(const Int2025T& lhs, const Int2025T& rhs) {
    return !(lhs < rhs);
}

bool operator<=(const Int2025T& lhs, const Int2025T& rhs) {
    return !(lhs > rhs);
}


Int2025T operator<<(const Int2025T& value, const int& shift) {
    Int2025T result = FromInt(0);
    if (shift >= kStructBitSize || shift < 0) {
        return result;
    }

    int shift_byte = shift / kByteSize;
    int shift_bit = shift % kByteSize;

    for (int i = kStructByteSize - 1; i >= 0; --i) {
        if (i >= shift_byte) {
            result.value[i] = value.value[i - shift_byte] << shift_bit;
            if (i > shift_byte && shift_bit != 0) {
                result.value[i] |= value.value[i - shift_byte - 1] >> (kByteSize - shift_bit);
            }
        } else {
            result.value[i] = 0;
        }
    }
    
    ChangeSignBit(result);
    return result;
}

Int2025T operator>>(const Int2025T& value, const int& shift) {
    Int2025T result = FromInt(0);
    if (shift >= kStructBitSize || shift < 0) {
        return result;
    }

    int shift_byte = shift / kByteSize;
    int shift_bit = shift % kByteSize;
    
    for (int i = 0; i <= kStructByteSize - 1 - shift_byte; ++i) {
        result.value[i] = value.value[i + shift_byte] >> shift_bit;
        if (i < kStructByteSize - 1 - shift_byte && shift_bit != 0) {
            result.value[i] |= value.value[i + shift_byte + 1] << (kByteSize - shift_bit);  
        }
        
    }
    
    bool last_byte = value.value[kStructByteSize - 1] & 1;
    if (last_byte) {
        int current_byte = 0;
        int current_bit = 0;
        uint8_t mask = last_byte;
        for (int i = kStructBitSize - 1; i >= kStructBitSize - 1 - shift; --i) {
            current_byte = i / kByteSize;
            current_bit = (i % kByteSize);
            mask = 1 << current_bit;
            result.value[current_byte] |= mask;
        }
    }
    
    return result;
}

Int2025T& operator+=(Int2025T& lhs, const Int2025T& rhs) {
    lhs = lhs + rhs;
    return lhs;
}

Int2025T& operator-=(Int2025T& lhs, const Int2025T& rhs) {
    lhs = lhs - rhs;
    return lhs;
}

Int2025T& operator*=(Int2025T& lhs, const Int2025T& rhs) {
    lhs = lhs * rhs;
    return lhs;
}

Int2025T& operator/=(Int2025T& lhs, const Int2025T& rhs) {
    lhs = lhs / rhs;
    return lhs;
}

Int2025T& operator<<=(Int2025T& lhs, const int& shift) {
    lhs = lhs << shift;
    return lhs;
}

Int2025T& operator>>=(Int2025T& lhs, const int& shift) {
    lhs = lhs >> shift;
    return lhs;
}

std::ostream& operator<<(std::ostream& stream, const Int2025T& value) {
    for (int i = kStructBitSize - 1; i >= 0; --i) {
        bool current_bit = (value.value[i / kByteSize] >> (i % kByteSize)) & 1;
        stream << current_bit;
    }

    return stream;
}