#include "effects.h"
#include "instruments.h"
#include "notes.h"
#include "parser.h"
#include "pattern.h"
#include "WavCoder.h"

#include <cctype>
#include <cstddef>
#include <iostream>
#include <string>
#include <map>
#include <vector>


std::vector<double> GenerateAndMixNotes(std::vector<CallNote> notes, dls_parser::ParsedData& parse_res) {
    double max_end_time = 0.0;
    double end_time = 0.0;
    for (std::size_t i = 0; i < notes.size(); ++i) {
        end_time = notes[i].start_second + notes[i].duration_seconds;
        if (end_time > max_end_time) {
            max_end_time = end_time;
        }
    }
    
    int summary_samples = static_cast<int>(max_end_time * kSamplingRate);
    std::vector<double> result(summary_samples, 0.0);
    
    std::vector<std::string> instrument_names;
    std::vector<std::vector<CallNote>> notes_for_instruments;
    
    for (const CallNote& note : notes) {
        bool instrument_found = false;
        
        for (std::size_t j = 0; j < instrument_names.size(); ++j) {
            if (instrument_names[j] == note.instrument) {
                notes_for_instruments[j].push_back(note);
                instrument_found = true;
                break;
            }
        }
        
        if (!instrument_found) {
            instrument_names.push_back(note.instrument);
            notes_for_instruments.push_back(std::vector<CallNote>());
            notes_for_instruments.back().push_back(note);
        }
    }
    
    std::vector<std::string> available_names;
    std::vector<Instruments*> available_instruments;
    
    struct TempPair {
        std::string name;
        Instruments* instrument;
    };
    std::vector<TempPair> temp_instruments;
    
    for (std::size_t instrum_index = 0; instrum_index < instrument_names.size(); ++instrum_index) {
        const std::string& instr_name = instrument_names[instrum_index];
        const std::vector<CallNote>& instr_notes = notes_for_instruments[instrum_index];
        
        Instruments* instrument = parse_res.instruments[instr_name];
        std::vector<double> instr_samples(summary_samples, 0.0);
        
        for (const CallNote& note : instr_notes) {
                      
            std::vector<double> samples = instrument->GenerateNote(note, parse_res.bpm);
            
            int sample_start = static_cast<int>(note.start_second * kSamplingRate);
            int sample_end = sample_start + static_cast<int>(samples.size());
            
            if (sample_end > static_cast<int>(instr_samples.size())) {
                instr_samples.resize(sample_end, 0.0);
            }
            
            for (std::size_t s = 0; s < samples.size(); ++s) {
                if (sample_start + static_cast<int>(s) < static_cast<int>(instr_samples.size())) {
                    instr_samples[sample_start + s] += samples[s];
                }
            }
        }
        
        instrument->ApplyEffect(instr_samples);
        
        if (instr_samples.size() > result.size()) {
            result.resize(instr_samples.size(), 0.0);
        }
        
        for (std::size_t s = 0; s < instr_samples.size(); ++s) {
            result[s] += instr_samples[s];
        }
    }
    
    for (std::size_t i = 0; i < result.size(); ++i) {
        if (result[i] > 1.0) {
            result[i] = 1.0;
        } else if (result[i] < -1.0) {
            result[i] = -1.0;
        }
    }
    
    return result;
}

int main() {
    
    dls_parser::ParsedData result_parse = dls_parser::ParseDls("../examples/badhand.txt");

    std::vector<CallNote> all_notes;

    result_parse.patterns["main"]->RenderPattern(result_parse.bpm, all_notes, 0.0);

    std::vector<double> samples = GenerateAndMixNotes(all_notes, result_parse);

    wav::WriteWavFile("wav_file.wav", samples);
}
