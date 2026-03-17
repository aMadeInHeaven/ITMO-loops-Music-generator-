#include <string>
#include <vector>
#include <cstddef>
#include <iostream>

#include "Instruments.h"
#include "Pattern.h"

void SampleEverything(int bpm, int sampling_rate, std::vector<Note>& notes) {
    float beat_seconds = 60.0f / bpm;

    for (size_t i = 0; i < notes.size(); ++i) {
        notes[i].start_samples = int(notes[i].start_beats * beat_seconds * sampling_rate);
        notes[i].duration_samples = int(notes[i].duration_beats * beat_seconds * sampling_rate);
    }
}

Pattern::Pattern(int resolution, const std::string& name) :
    resolution_(resolution),
    name_(name) {}

Pattern::~Pattern() {
    for (Call* call : calls_) {
        delete call;
    }
}

NoteCall::NoteCall(Note note, Pattern* parent) :
    note_(note),
    parent_(parent) {}

PatternCall::PatternCall(int start, Pattern* current, Pattern* parent) :
    start_(start),
    current_(current),
    parent_(parent) {}

int Pattern::GetResolution() {
    return resolution_;
}

void Pattern::AddCall(Call* call) {
    calls_.push_back(call);
}

void Pattern::GenerateNote(std::vector<Note>& notes, float ofset) {
    for (size_t i = 0; i < calls_.size(); ++i) {
        calls_[i]->GenerateNote(notes, ofset);
    }
}

void NoteCall::GenerateNote(std::vector<Note>& notes, float ofset) {
    float units = 1.0f / parent_->GetResolution();

    note_.start_beats = ofset + note_.start_units * units;
    note_.duration_beats = note_.duration_units * units;
    
    notes.push_back(note_);
}

void PatternCall::GenerateNote(std::vector<Note>& notes, float ofset) {
    float units = 1.0f / parent_->GetResolution();
    
    current_->GenerateNote(notes, ofset + start_ * units);
}


#ifdef DEBUG
void Pattern::Debug() const {
    std::cout << "Pattern '" << name_ << "' resolution=" << resolution_ << "\n";

    for (auto* call : calls_) {
        if (auto* note_call = dynamic_cast<NoteCall*>(call)) {

            const Note& n = note_call->GetNote();

            std::cout << "  Note: start_units=" << n.start_units
                      << " freq=" << n.frequency
                      << " duration=" << n.duration_units
                      << " inst=" << n.instrument->GetName()
                      << " vel=" << n.velocity
                      << "\n";

        } else if (auto* pattern_call = dynamic_cast<PatternCall*>(call)) {

            std::cout << "  PatternCall: start=" << pattern_call->GetStart()
                      << " -> " << pattern_call->GetCurrent()->GetResolution()
                      << " (pattern)\n";
        }
    }
}
#endif
