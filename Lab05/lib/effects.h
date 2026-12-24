#pragma once
#include <vector>


const double kSamplingRate = 44100.0;
const double kMPi = 3.14159265358979323846;

class Effects {
public:
    Effects();
    virtual void ApplyEffect(std::vector<double>& instrument_output) const = 0;
};


class Gain : public Effects {
private:
    double gain_ = 0.0;
public:
    Gain(const double gain);
    void ApplyEffect(std::vector<double>& instrument_output) const ;
};  

class Echo : public Effects {
private:
    double delay_ = 0.0;
    double decay_ = 0.0;
public:
    Echo(const double delay, const double decay);
    void ApplyEffect(std::vector<double>& instrument_output) const ;
};

class Tremolo : public Effects {
private:
    double freq_ = 0.0;
    double depth_ = 0.0;
public:
    Tremolo(const int freq, const double depth);
    void ApplyEffect(std::vector<double>& instrument_output) const ;
};