#include "instruments.h"
#include "effects.h"
#include "notes.h"
#include "WavCoder.h"

#include <cmath>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>



double Instruments::CalculateAttackReleaseCurve(int position, int duration_samples) const {

    if (attack_samples_ > 0.0 && position < attack_samples_) {
        return static_cast<double>(position) / attack_samples_;
    }
    if (position < duration_samples) {
        return 1.0;
    }
    if (release_samples_ > 0.0 && position - duration_samples < release_samples_) {
        return 1.0 - static_cast<double>(position - duration_samples) / release_samples_;
    }
    return 0.0;
}

void Instruments::ApplyEffect(std::vector<double>& instr_outp) const {
    for (const Effects* effect : effects_) {
        effect->ApplyEffect(instr_outp);
    }
}

std::map<std::string, double> Instruments::note_list_ = wav::GetNotesFrequencyMap();

Instruments::Instruments(const std::string& name, double attack, double release, const std::vector<Effects*>& effects) : 
    name_(name), attack_samples_(attack * kSamplingRate),
    release_samples_(release * kSamplingRate), effects_(effects) {}


Instruments::~Instruments() {
    for (Effects* effect : effects_) {
        delete effect;
    }
}

void Sampler::InstallLoopPositoins(const std::string& loop_str) {
    loop_start_ = 0;
    loop_end_ = 0;
    
    if (loop_str.empty()) {
        return;
    }
    
    size_t comma_pos = loop_str.find(',');
    if (comma_pos == std::string::npos) {
        std::cerr << "Bad loop format\n";
        return;
    }
    
    loop_start_ = std::stoi(loop_str.substr(0, comma_pos));
    loop_end_ = std::stoi(loop_str.substr(comma_pos + 1));
    
    if (loop_end_ <= loop_start_) {
        std::cout << "Incrrect loop positoins\n";
        loop_start_ = 0;
        loop_end_ = 0;
    }
}


Sampler::Sampler(const std::string& name,
                double attack, double release, 
                const std::vector<Effects*>& effects,
                const std::string& sample_path,
                const std::string& loop,
                const std::string& root) :
    Instruments(name, attack, release, effects),
    sample_path_(sample_path), root_(root) {

    wav::DownloadWavFile(sample_path, original_samples_);
    InstallLoopPositoins(loop);
}


std::vector<double> Sampler::GenerateNote(const CallNote& note, 
        const int bpm) const {

    int duration_samples = static_cast<int>(note.duration_seconds * kSamplingRate);
    int count_samples = static_cast<int>(duration_samples + release_samples_);

    double frequency = note_list_[note.pitch];
    double root_frequency = note_list_[root_];
    double step = frequency / root_frequency;

    std::vector<double> samples;
    samples.reserve(count_samples);

    double cur_sample = 0.0;
    double sample_value = 0.0;

    bool have_loop_params = loop_start_ < loop_end_;

    for (int i = 0; i < count_samples; ++i) {
        if (have_loop_params) {
            while (cur_sample >= loop_end_) {
                cur_sample = loop_start_ + (cur_sample - loop_end_);
            }
        }
        
        int sample_index = static_cast<int>(cur_sample);
        double fractional_part = cur_sample - sample_index;

        sample_value = 0.0;
        if (sample_index < original_samples_.size() - 1) {
            sample_value = original_samples_[sample_index] * (1 - fractional_part) 
                         + original_samples_[sample_index + 1] * fractional_part;
        } else if (sample_index == original_samples_.size() - 1) {
            sample_value = original_samples_[sample_index];
        } else {
            if (!have_loop_params) {
                break;
            }
        }

        sample_value *= CalculateAttackReleaseCurve(i, duration_samples);
        sample_value *= note.velocity / 100.0;

        samples.push_back(sample_value);

        cur_sample += step;
    }
    return samples;
}


Square::Square(const std::string& name, 
            double attack, double release,
            const std::vector<Effects*>& effects, double duty) :
    Instruments(name, attack, release, effects),
    duty_(duty / 100.0){}


std::vector<double> Square::GenerateNote(const CallNote& note, 
        const int bpm) const {
        
    int duration_samples = static_cast<int>(note.duration_seconds * kSamplingRate);
    int count_samples = static_cast<int>(duration_samples + release_samples_);

    double frequency = note_list_[note.pitch];
    double phase = 0.0;
    double step = (2.0 * kMPi * frequency) / kSamplingRate;
    
    std::vector<double> samples(count_samples);
    
    double cur_duty = duty_ * 2 * kMPi;
    for (int i = 0; i < count_samples; ++i) {
        double sample = (phase < cur_duty ? 1.0 : -1.0);

        sample *= CalculateAttackReleaseCurve(i, duration_samples);
        sample *= note.velocity / 100.0;

        samples[i] = sample;

        phase += step;
        if (phase > 2.0 * kMPi) {
            phase -= 2.0 * kMPi;
        }
    }
    return samples;
}


Sine::Sine(const std::string& name, double attack, double release,
        const std::vector<Effects*>& effects) : 
    Instruments(name, attack, release, effects) {}


std::vector<double> Sine::GenerateNote(const CallNote& note, 
    const int bpm) const {
    
    int duration_samples = static_cast<int>(note.duration_seconds * kSamplingRate);
    int count_samples = static_cast<int>(duration_samples + release_samples_);

    std::vector<double> samples(count_samples);
    double frequency = note_list_[note.pitch];

    double phase = 0.0;
    double step = (2.0 * kMPi * frequency) / kSamplingRate; 
    
    for (int i = 0; i < count_samples; ++i) {
        double sample = sin(phase);
        sample *= CalculateAttackReleaseCurve(i, duration_samples);
        sample *= note.velocity / 100.0;

        samples[i] = sample;

        phase += step;
        if (phase > 2.0 * kMPi) {
            phase -= 2.0 * kMPi;
        }
    }
    return samples;

}


Triangle::Triangle(const std::string& name, double attack, double release,
            const std::vector<Effects*>& effects) : 
    Instruments(name, attack, release, effects) {}


std::vector<double> Triangle::GenerateNote(const CallNote& note, const int bpm) const {
    
    int duration_samples = static_cast<int>(note.duration_seconds * kSamplingRate);
    int count_samples = static_cast<int>(duration_samples + release_samples_);

    std::vector<double> samples(count_samples);
    double frequency = note_list_[note.pitch];

    double phase = 0.0;
    double step = (2.0 * kMPi * frequency) / kSamplingRate; 
    
    for (int i = 0; i < count_samples; ++i) {
        double sample = 0.0;
        if (phase < kMPi) {
            sample = -1.0 + (2.0 / kMPi) * phase; 
        } else {
            sample = 3.0 - (2.0 / kMPi) * phase;
        }
        sample *= CalculateAttackReleaseCurve(i, duration_samples);
        sample *= note.velocity / 100.0;

        samples[i] = sample;

        phase += step;
        if (phase > 2.0 * kMPi) {
            phase -= 2.0 * kMPi;
        }
    }
    return samples;
}