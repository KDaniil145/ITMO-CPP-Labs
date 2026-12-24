#pragma once
#include <string> 
#include <cstdint>

struct PatternNote {
    int start_units = 0;
    std::string instrument = "";
    std::string pitch = "";
    int duration_units = 0;
    int velocity = 0;
};


struct CallNote {
    double start_second = 0.0;
    std::string instrument = "";
    std::string pitch = "";
    double duration_seconds = 0.0;
    int velocity = 0;
};