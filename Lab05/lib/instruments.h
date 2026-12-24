#pragma once
#include "effects.h"
#include "notes.h"
#include "pattern.h"
#include "WavCoder.h"

#include <cstdint>
#include <string>
#include <vector>
#include <map>

class Instruments {
private:
    std::string name_ = "";
    std::vector<Effects*>effects_;
    
protected:
    double attack_samples_ = 0.0;
    double release_samples_ = 0.0;
    static std::map<std::string, double> note_list_ ;

    double CalculateAttackReleaseCurve(int position, int count_samples) const ;

public:
    Instruments(const std::string& name, double attack, double release, const std::vector<Effects*>& effects);
    virtual ~Instruments() = 0;

    Instruments(const Instruments&) = delete;
    Instruments& operator=(const Instruments&) = delete;

    Instruments(Instruments&&) = delete;
    Instruments& operator=(Instruments&&) = delete;
    
    virtual std::vector<double> GenerateNote(const CallNote& note, const int bpm) const = 0;

    void ApplyEffect(std::vector<double>& instr_outp) const ;

};

class Sampler : public Instruments {
private:
    std::string sample_path_ = "";
    std::vector<double> original_samples_;
    int loop_start_ = 0;
    int loop_end_ = 0;
    std::string root_ = "";

    void InstallLoopPositoins(const std::string& loop_str) ;

public:
    Sampler(const std::string& name, double attack, double release, 
        const std::vector<Effects*>&effects, const std::string& sample_path,
        const std::string& loop, const std::string& root);
    
    std::vector<double> GenerateNote(const CallNote& note, 
        const int bpm) const override ;
};


class Square : public Instruments {
private: 
    double duty_ = 0.0;

public:
    Square(const std::string& name, double attack, double release,
        const std::vector<Effects*>& effects, double duty);
    
    std::vector<double> GenerateNote(const CallNote& note, 
        const int bpm) const override ;
};


class Sine : public Instruments {
private: 

public: 
    Sine(const std::string& name, double attack, double release,
        const std::vector<Effects*>& effects);

    std::vector<double> GenerateNote(const CallNote& note, 
        const int bpm) const override ;
};


class Triangle : public Instruments {
private: 

public:
    Triangle(const std::string& name, double attack, double release,
            const std::vector<Effects*>& effects);

    std::vector<double> GenerateNote(const CallNote& note, 
    const int bpm) const override ;
};


