#pragma once
#include "notes.h"
#include <cstdint>
#include <vector>


class Pattern {
public:
    struct CallPattern {
        int start_unit = 0;
        Pattern* pattern;
    };

private:
    std::string name_ = "";
    int resolution_ = 0;
    std::vector<PatternNote>notes_;
    std::vector<CallPattern> patterns_;

public:
    Pattern(const std::string& name, const int resolution,
        const std::vector<PatternNote>& notes,
        const std::vector<CallPattern>& patterns);


    void RenderPattern(int bpm, std::vector<CallNote>& output_data, double offset_seconds) const ; 
};