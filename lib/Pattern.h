#pragma once

#include <vector>
#include <string>
#include <cstdint>

#include "Instruments.h"
#include "Effects.h"


void SampleEverything(int bpm, int sampling_rate, std::vector<Note>& notes);

class Call;
class Pattern;

class Pattern {
public:
    Pattern(int resolution, const std::string& name);

    ~Pattern();
    Pattern(const Pattern&) = delete;
    Pattern& operator=(const Pattern& pat) = delete;
#ifdef DEBUG
    void Debug() const;
#endif
    void AddCall(Call* call);
    void GenerateNote(std::vector<Note>& notes, float ofset);
    int GetResolution();
private:
    int resolution_;
    std::string name_;
    std::vector<Call*> calls_;
};

class Call {
public:
    virtual ~Call() = default;

    virtual void GenerateNote(std::vector<Note>& notes, float ofset) = 0;
};

class NoteCall final : public Call {
public:
    NoteCall(Note note, Pattern* parent);

    void GenerateNote(std::vector<Note>& notes, float ofset) override;
#ifdef DEBUG    
    const Note& GetNote() const { return note_; }
    Pattern* GetParent() const { return parent_; }
#endif
private:
    Note note_;
    Pattern* parent_;
};

class PatternCall final : public Call {
public:
    PatternCall(int start, Pattern* current, Pattern* parent);

    void GenerateNote(std::vector<Note>& notes, float ofset) override;

#ifdef DEBUG
    int GetStart() const { return start_; }
    Pattern* GetCurrent() const { return current_; }
    Pattern* GetParent() const { return parent_; }
#endif
private:
    int start_;

    Pattern* current_;
    Pattern* parent_;
};