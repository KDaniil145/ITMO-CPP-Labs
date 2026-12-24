#pragma once
#include <string>
#include <vector>
#include <cstdint>


namespace russian_string_util {

    std::string ToLowerRussian(const std::string& str);

    std::vector<uint16_t> RussianToUtf16(const std::string& str);
    
    size_t GetLevenshtainDistance(const std::string& first, const std::string& second);

} // namespace russian_string_util