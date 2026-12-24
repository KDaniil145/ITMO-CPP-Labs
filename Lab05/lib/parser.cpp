#include "parser.h"

#include "notes.h"
#include "effects.h"
#include "pattern.h"
#include "instruments.h"

#include <cctype>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <map>
#include <vector>


namespace dls_parser {

namespace parser_parts {
    std::string TrimSpaces(const std::string& str) {
        size_t start = 0;
        while (start < str.length() && std::isspace(str[start])) {
            ++start;
        }

        size_t end = str.length();
        while (end > start && std::isspace(str[end - 1])) {
            --end;
        }

        return str.substr(start, end - start);
    }

    std::vector<std::string> Split(const std::string& str, char delimiter) {
        std::vector<std::string> tokens;
        std::stringstream stream(str);
        std::string token;

        while (std::getline(stream, token, delimiter)) {
            token = TrimSpaces(token);
            if (!token.empty()) {
                tokens.push_back(token);
            }
        }

        return tokens;
    }

    std::string RemoveComment(const std::string& str) {
        for (int i = 0; i < str.length(); ++i) {
            if (str[i] == '#') {
                if (i == 0 || str[i - 1] == ' ') {
                    return str.substr(0, i);
                }
            }
        }
        return str;
    }


    void ParseBpm(const std::string& line, ParsedData& data) {
        std::string bpm_str = line.substr(4);
        data.bpm = std::stoi(TrimSpaces(bpm_str));
    }


    void ParseInstrumentHeader(const std::string& line,
                                std::string& current_section,
                                std::string& instrument_name,
                                std::string& instrument_type) {
        current_section = "instrument";
        std::vector<std::string> tokens = Split(line.substr(11), ' ');
        instrument_name = tokens[0];
        instrument_type = tokens[1];
    }

    Instruments* CreateInstrument(const std::string& name,
                                    const std::string& type,
                                    std::map<std::string, std::string>& params,
                                    std::vector<Effects*>& effects) {

        if (type == "sampler") {
            double attack = params.count("attack") ? std::stod(params["attack"]) : 0.0;
            double release = params.count("release") ? std::stod(params["release"]) : 0.0;
            return new Sampler(name, attack, release, effects, params["sample"], params["loop"], params["root"]);
        }
        else if (type == "square") {
            double duty = params.count("duty") ? std::stod(params["duty"]) : 50.0;
            double attack = params.count("attack") ? std::stod(params["attack"]) : 0.0;
            double release = params.count("release") ? std::stod(params["release"]) : 0.0;
            return new Square(name, attack, release, effects, duty);
        }
        else if (type == "sine") {
            double attack = params.count("attack") ? std::stod(params["attack"]) : 0.0;
            double release = params.count("release") ? std::stod(params["release"]) : 0.0;
            return new Sine(name, attack, release, effects);
        }
        else if (type == "triangle") {
            double attack = params.count("attack") ? std::stod(params["attack"]) : 0.0;
            double release = params.count("release") ? std::stod(params["release"]) : 0.0;
            return new Triangle(name, attack, release, effects);
        }
        return nullptr;
    }

    void FinishInstrumentSection(ParsedData& data,
                                    std::string& section,
                                    std::string& name,
                                    std::string& type,
                                    std::map<std::string, std::string>& params,
                                    std::vector<Effects*>& effects) {
        Instruments* instrument = CreateInstrument(name, type, params, effects);
        data.instruments[name] = instrument;
        
        params.clear();
        effects.clear();
        section.clear();
    }

    void ParseEffect(const std::string& line,
                        std::vector<Effects*>& effects) {
        std::vector<std::string> tokens = Split(line.substr(7), ' ');
        std::map<std::string, std::string> params;

        for (size_t i = 1; i < tokens.size(); ++i) {
            size_t eq = tokens[i].find('=');
            if (eq != std::string::npos) {
                params[tokens[i].substr(0, eq)] = tokens[i].substr(eq + 1);
            }
        }

        Effects* effect = nullptr;
        if (tokens[0] == "gain") {
            effect = new Gain(std::stod(params["gain"]));
        } 
        else if (tokens[0] == "echo") {
            effect = new Echo(std::stod(params["delay"]), std::stod(params["decay"]));
        } 
        else if (tokens[0] == "tremolo") {
            effect = new Tremolo(std::stod(params["freq"]), std::stod(params["depth"]));
        }

        if (effect) {
            effects.push_back(effect);
        }
    }


    void ParsePatternHeader(const std::string& line,
                            std::string& section,
                            std::string& name,
                            int& resolution,
                            std::vector<PatternNote>& notes,
                            std::vector<Pattern::CallPattern>& calls) {
        section = "pattern";
        std::vector<std::string> tokens = Split(line.substr(8), ' ');
        if (tokens.size() >= 3) {
            name = tokens[0];
            resolution = std::stoi(tokens[2]);
            notes.clear();
            calls.clear();
        }
    }

    void FinishPatternSection(ParsedData& data,
                                std::string& section,
                                const std::string& name,
                                int resolution,
                                std::vector<PatternNote>& notes,
                                std::vector<Pattern::CallPattern>& calls) {
        Pattern* pattern = new Pattern(name, resolution, notes, calls);
        data.patterns[name] = pattern;
        section.clear();
    }

    void ParsePatternBody(const std::string& line,
                            std::vector<PatternNote>& notes,
                            std::vector<Pattern::CallPattern>& calls,
                            ParsedData& data) {
        std::vector<std::string> tokens = Split(line, ' ');
        int start_unit = std::stoi(tokens[0]);

        if (tokens[1][0] == '@') {
            Pattern::CallPattern call;
            call.start_unit = start_unit;
            call.pattern = data.patterns[tokens[1].substr(1)];
            calls.push_back(call);
        } else {
            PatternNote note;
            note.start_units = start_unit;
            note.instrument = tokens[1];
            note.pitch = tokens[2];
            note.duration_units = std::stoi(tokens[3]);
            note.velocity = std::stoi(tokens[4]);
            notes.push_back(note);
        }
    }
}; // namespace parser_parts


    ParsedData ParseDls(const std::string& file_name) {
        ParsedData data;
        std::ifstream file(file_name);
        if (!file.is_open()) {
            std::cerr << "File not open\n";
            return data;
        }

        std::string line;
        std::string section;
        std::string instrument_name;
        std::string instrument_type;
        std::map<std::string, std::string> instrument_params;
        std::vector<Effects*> effects;

        std::string pattern_name;
        int pattern_resolution = 1;
        std::vector<PatternNote> pattern_notes;
        std::vector<Pattern::CallPattern> pattern_calls;

        while (std::getline(file, line)) {
            line = parser_parts::RemoveComment(line);
            line = parser_parts::TrimSpaces(line);

            if (line.empty()) {
                continue;
            }

            if (line.substr(0, 4) == "bpm ") {
                parser_parts::ParseBpm(line, data);
            }
            else if (line.substr(0, 11) == "instrument ") {
                parser_parts::ParseInstrumentHeader(line, section, instrument_name, instrument_type);
            }
            else if (line.substr(0, 8) == "pattern ") {
                parser_parts::ParsePatternHeader(line, section,
                                    pattern_name,
                                    pattern_resolution,
                                    pattern_notes,
                                    pattern_calls);
            }
            else if (line == "end") {
                if (section == "instrument") {
                    parser_parts::FinishInstrumentSection(data, section, instrument_name,
                                            instrument_type, instrument_params, effects);
                } else if (section == "pattern") {
                    parser_parts::FinishPatternSection(data, section,
                                            pattern_name,
                                            pattern_resolution,
                                            pattern_notes,
                                            pattern_calls);
                }
            }
            else if (section == "instrument") {
                if (line.substr(0, 7) == "effect ") {
                    parser_parts::ParseEffect(line, effects);
                } else {
                    size_t eq = line.find('=');
                    if (eq != std::string::npos) {
                        instrument_params[
                            parser_parts::TrimSpaces(line.substr(0, eq))] =
                            parser_parts::TrimSpaces(line.substr(eq + 1));
                    }
                }
            }
            else if (section == "pattern") {
                parser_parts::ParsePatternBody(line, pattern_notes, pattern_calls, data);
            }
        }

        return data;
    }
}; // namespace dls_parser
