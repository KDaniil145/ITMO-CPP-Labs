#include "pattern.h"
#include "notes.h"
#include <string>
#include <vector>

Pattern::Pattern(const std::string& name, int resolution,
        const std::vector<PatternNote>& notes,
        const std::vector<CallPattern>& patterns) : 
        name_(name), resolution_(resolution), notes_(notes), patterns_(patterns)
        {}

void Pattern::RenderPattern(int bpm, std::vector<CallNote>& output_data, double offset_seconds) const {
    double unit = 60.0 / bpm / resolution_;

    for (const PatternNote& note : notes_) {
        CallNote note_with_offset;

        note_with_offset.instrument = note.instrument;
        note_with_offset.pitch = note.pitch;
        note_with_offset.velocity = note.velocity;

        note_with_offset.start_second = offset_seconds + note.start_units * unit;
        note_with_offset.duration_seconds = note.duration_units * unit;

        output_data.push_back(note_with_offset);
    }
    for (const CallPattern& pattern : patterns_) {
        double new_offset = offset_seconds + pattern.start_unit * unit;
        pattern.pattern->RenderPattern(bpm, output_data, new_offset);
    }
}