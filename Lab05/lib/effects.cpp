#include "effects.h"

#include <cstddef>
#include <cmath>
#include <vector>

Effects::Effects() = default;

Gain::Gain(const double gain) : gain_(gain) {}

void Gain::ApplyEffect(std::vector<double>& instrument_output) const {
    for (std::size_t t = 0; t < instrument_output.size(); ++t) {
        instrument_output[t] *= gain_;
    }
}

Echo::Echo(const double delay, const double decay) :
    delay_(delay), decay_(decay) {}

void Echo::ApplyEffect(std::vector<double>& instrument_output) const {
    int delay_in_samples = static_cast<int>(delay_ * kSamplingRate);
    instrument_output.resize(instrument_output.size() + delay_in_samples);

    for (std::size_t t = delay_in_samples; t < instrument_output.size(); ++t) {
        instrument_output[t] += decay_ * instrument_output[t - delay_in_samples];
    }
}


Tremolo::Tremolo(const int freq, const double depth) : 
    freq_(freq), depth_(depth) {}


void Tremolo::ApplyEffect(std::vector<double>& instrument_output) const {
    for (std::size_t t = 0; t < instrument_output.size(); ++t) {
        instrument_output[t] *= (1 - depth_ + depth_ * sin(2 * kMPi * freq_ * t / kSamplingRate));
    }
}