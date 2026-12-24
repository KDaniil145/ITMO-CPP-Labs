#pragma once
#include "notes.h"
#include "pattern.h"
#include "instruments.h"

#include <map>
#include <vector>




namespace dls_parser {
    struct ParsedData {
        int bpm = 0;
        std::map<std::string, Instruments*> instruments;
        std::map<std::string, Pattern*> patterns;

        ParsedData() = default;

        ParsedData(const ParsedData&) = delete;
        ParsedData& operator=(const ParsedData&) = delete;

        ParsedData(ParsedData&& other) noexcept
            : bpm(other.bpm),
            instruments(std::move(other.instruments)),
            patterns(std::move(other.patterns)) {
            other.bpm = 0;
        }
        ParsedData& operator=(ParsedData&& other) = delete;

        ~ParsedData() {
            while (!instruments.empty()) {
                delete instruments.begin()->second;
                instruments.erase(instruments.begin());
            }
            while (!patterns.empty()) {
                delete patterns.begin()->second;
                patterns.erase(patterns.begin());
            }
        }
    };
    ParsedData ParseDls(const std::string& file_name);  
}; // namespacce dls_parser
