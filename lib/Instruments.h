#pragma once

#include <vector>
#include <string>
#include <cstdint>

#include "Effects.h"

class Instrument;

struct Note {
    int start_units;
    float start_beats;
    int start_samples;
    
    Instrument* instrument;
    float frequency;
    
    int duration_units;
    float duration_beats;
    int duration_samples;

    int velocity;
};

struct WavHeader {
    char riff[4] = {};
    uint32_t chunk_size = 0;

    char wave[4] = {};
    char fmt[4] = {};
    uint32_t fmt_chunk_size = 0;
    uint16_t compression_code = 0;
    uint16_t number_of_channels = 0;
    uint32_t sample_rate = 0;
    uint32_t bytes_per_second = 0;
    uint16_t block_align = 0;
    uint16_t bits_per_sample = 0;

    char data[4] = {};
    uint32_t data_size = 0;
};

class Instrument {
public:
    Instrument(const std::string& name, float attack, float release, const std::vector<Effect*>& ef);
    
    virtual ~Instrument();
    Instrument(const Instrument& in) = delete;
    Instrument& operator=(const Instrument& in) = delete;

    float GetRelease() {return release_;}

    virtual std::vector<float> Render(const Note& note, int sampling_rate) = 0;
    void EffectRender(std::vector<float>& rendered, int sampling_rate);

#ifdef DEBUG
    const std::string& GetName() const { return name_;}
#endif
protected:
    std::string name_;
    float attack_;
    float release_;
    std::vector<Effect*> effects_;

    float AttackRelaseCoef(int sample, int note_duration) const;
};

class Sampler final : public Instrument {
public:
    Sampler(const std::string& name, float attack, float release, 
        const std::string& sample, float frequency, int loop_begin, int loop_end, const std::vector<Effect*>& ef);

    std::vector<float> Render(const Note& note, int sampling_rate) override;
private:
    std::vector<float> sample_data_;
    float root_frequency_;
    int loop_begin_;
    int loop_end_;
};

class Square final : public Instrument {
public:
    Square(const std::string& name, float attack, float release, int duty, const std::vector<Effect*>& ef);

    std::vector<float> Render(const Note& note, int sampling_rate) override;
private:
    int duty_;
};

class Sine final : public Instrument {
public:
    Sine(const std::string& name, float attack, float release, const std::vector<Effect*>& ef);

    std::vector<float> Render(const Note& note, int sampling_rate) override;
};

class Triangle final : public Instrument {
public:
    Triangle(const std::string& name, float attack, float release, const std::vector<Effect*>& ef);

    std::vector<float> Render(const Note& note, int sampling_rate) override;
};