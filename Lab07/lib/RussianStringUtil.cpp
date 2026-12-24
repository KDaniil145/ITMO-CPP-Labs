#include "RussianStringUtil.h"

#include <string>
#include <cstdint>
#include <vector>
#include <cstddef>
#include <algorithm>


namespace {
    const unsigned char kRusFirstBit = 0xD0;

    const unsigned char kD0UpperStart = 0x90;
    const unsigned char kD0UpperLast = 0x9F;

    const unsigned char kD1UpperStart = 0xA0;
    const unsigned char kD1UpperLast = 0xAF;

    const unsigned char kRusCaseOffset = 0x20;

    const unsigned char kYoUpperSecond = 0x81;
    const unsigned char kYoLowerSecond = 0x91;
}


namespace russian_string_util {



std::string ToLowerRussian(const std::string& str) {
    std::string result = str;

    for (size_t i = 0; i + 1 < str.length(); ++i) {
        unsigned char bit1 = static_cast<unsigned char>(result[i]);
        unsigned char bit2 = static_cast<unsigned char>(result[i + 1]);

        if (bit1 == kRusFirstBit && kD0UpperStart <= bit2 && bit2 <= kD0UpperLast) {
            result[i + 1] += kRusCaseOffset;
            ++i;

        } else if (bit1 == kRusFirstBit && kD1UpperStart <= bit2 && bit2 <= kD1UpperLast) {
            result[i] = kRusFirstBit + static_cast<unsigned char>(1);
            result[i + 1] -= kRusCaseOffset;
            ++i;

        } else if (bit1 == kRusFirstBit && bit2 == kYoUpperSecond) {
            result[i] = kRusFirstBit + static_cast<unsigned char>(1);
            result[i + 1] = kYoLowerSecond;
            ++i;
        }
    }

    return result;
}


std::vector<uint16_t> RussianToUtf16(const std::string& str) {
    std::vector<uint16_t> result;

    for (size_t i = 0; i < str.length(); ++i) {
        unsigned char bit1 = str[i];

        if (bit1 == kRusFirstBit || bit1 == kRusFirstBit + 1) {
            result.push_back((static_cast<uint16_t>(bit1) << 8) | str[i + 1]);
            ++i;

        } else {
            result.push_back(bit1);
        }
    }

    return result;
}


size_t GetLevenshtainDistance(const std::string& first, const std::string& second) {

    std::vector<uint16_t> word1 = RussianToUtf16(ToLowerRussian(first));
    std::vector<uint16_t> word2 = RussianToUtf16(ToLowerRussian(second));

    const size_t n = word1.size();
    const size_t m = word2.size();

    if (n == 0) {
        return m;
    }
    if (m == 0) {
        return n;
    }


    std::vector<size_t> previous_line_dp(m + 1);
    
    for (int i = 0; i <= m; ++i) {
        previous_line_dp[i] = i;
    }
    
    std::vector<size_t> curr_line_dp(m + 1);
    size_t dp = 0;

    for (size_t i = 0; i < n; ++i) {
        curr_line_dp[0] = i + 1;
        
        for (size_t j = 0; j < m; ++j) {

            dp = std::min(curr_line_dp[j] + 1, previous_line_dp[j + 1] + 1);

            dp = std::min(dp, previous_line_dp[j] + (word1[i] != word2[j]));

            curr_line_dp[j + 1] = dp;
        }

        previous_line_dp = curr_line_dp;
    }

    return previous_line_dp[m];
}

}