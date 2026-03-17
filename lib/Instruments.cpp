#include <iostream>
#include <cstdint>
#include <fstream>
#include <ios>
#include <vector>
#include <cmath>
#include <string>
#include <cstring>

#include "Instruments.h"
#include "Effects.h"

bool CheckWaveHeader(WavHeader& header) {
    bool result = true;

    if (strncmp(header.riff, "RIFF", 4) != 0) {
        std::cerr << "Wrong format(not RIFF)\n";
        result = false;
    }

    if (strncmp(header.wave, "WAVE", 4) != 0) {
        std::cerr << "Wrong format(not WAVE)\n";
        result = false;
    }

    if (strncmp(header.fmt, "fmt ", 4) != 0) {
        std::cerr << "Wrong format(not fmt )\n";
        result = false;
    }

    if (header.compression_code != 1) {
        std::cerr << "Only 1 in our case\n";
        result = false;
    }

    if (header.number_of_channels != 1) {
        std::cerr << "Can handle only mono\n";
        result = false;
    }

    if (header.sample_rate != kSamplingRate) {
        std::cerr << "Wrong sample rate\n";
        result = false;
    }

    if (header.bits_per_sample != 16) {
        std::cerr << "Can handle only 16 bits per sample\n";
        result = false;
    }

    if (strncmp(header.data, "data", 4) != 0) {
        std::cout << "Wrong format no data\n";
        result = false;
    }

    if (header.fmt_chunk_size != 16) {
        std::cerr << "fmt chunk size is not 16\n";
        result = false;
    }

    if (header.block_align != 2) {
        std::cerr << "Invalid block_align (need 2)\n";
        result = false;
    }

    if (header.bytes_per_second != header.sample_rate * header.block_align) {
        std::cerr << "Invalid byte rate\n";
        result = false;
    }

    return result;
}

Instrument::Instrument(const std::string& name, float attack, float release, const std::vector<Effect*>& ef) :
    name_(name),
    attack_(attack * kSamplingRate),
    release_(release * kSamplingRate),
    effects_(ef) {
    // effects_.reserve(ef.size());
    // for (size_t i = 0; i < ef.size(); ++i) {
    //     effects_.push_back(ef[i]);
    // }
}

Instrument::~Instrument() {
    for (Effect* ef : effects_) {
        delete ef;
    }
}

Sampler::Sampler(const std::string& name, float attack, float release, 
        const std::string& sample, float frequency, int loop_begin, int loop_end, const std::vector<Effect*>& ef) :
        Instrument(name, attack, release, ef),
        root_frequency_(frequency),
        loop_begin_(loop_begin),
        loop_end_(loop_end) {

    WavHeader header;
    std::ifstream wav_file(sample, std::ios::binary);
    if (!wav_file) {
        std::cerr << sample << '\n';
        std::cerr << "Can't open sample\n";
        return;
    }

    wav_file.read(reinterpret_cast<char*>(&header), sizeof(header));

    if (wav_file.gcount() != sizeof(header) || !CheckWaveHeader(header)) {
        std::cerr << "Bad header\n";
        wav_file.close();
        return;
    }

    std::vector<int16_t> data_wav(header.data_size/2);
    wav_file.read(reinterpret_cast<char*>(data_wav.data()), header.data_size);
    if (wav_file.gcount() != header.data_size) {
        std::cerr << "Not enogh data in file\n";
        wav_file.close();
        return;
    }
    
    sample_data_.resize(header.data_size/2);

    for (size_t i = 0; i < data_wav.size(); ++i) {
        sample_data_[i] = data_wav[i] / 32768.0f;
    }

    wav_file.close();
};

Square::Square(const std::string& name, float attack, float release, int duty, const std::vector<Effect*>& ef) :
    Instrument(name, attack, release, ef), 
    duty_(duty) {}

Sine::Sine(const std::string& name, float attack, float release, const std::vector<Effect*>& ef) :
    Instrument(name, attack, release, ef) {}

Triangle::Triangle(const std::string& name, float attack, float release, const std::vector<Effect*>& ef) :
    Instrument(name, attack, release, ef) {}


void Instrument::EffectRender(std::vector<float>& rendered, int sampling_rate) {
    for (Effect* e : effects_) {
        e->ApplyEffect(rendered, sampling_rate);
    }
}

float Instrument::AttackRelaseCoef(int sample, int note_duration) const {
    if (attack_ > 0 && sample < attack_) {
        return static_cast<float>(sample) / attack_;
    }

    if (release_ > 0 && sample >= note_duration && sample < note_duration + release_) {
        return static_cast<float>(note_duration + release_ - sample) / release_;
    }

    return 1.0f;
}

std::vector<float> Sampler::Render(const Note& note, int sampling_rate) {
    std::vector<float> result(note.duration_samples + release_);

    float cur = 0.0f;
    float add = note.frequency / root_frequency_;

    bool is_loop = (loop_begin_ < loop_end_ && loop_end_ >= 0 && loop_begin_ >= 0);
    int loop_size = loop_end_ - loop_begin_;

    int sample_index = 0;
    float cur_val = 0.0f;

    for (size_t i = 0; i < note.duration_samples + release_; ++i) {
        sample_index = (int)cur;
        cur_val = 0.0f;

        if (sample_index < sample_data_.size()) {
            cur_val = sample_data_[sample_index];
        }
        
        cur_val *= AttackRelaseCoef(i, note.duration_samples);
        cur_val *= (note.velocity / 100.0f);

        result[i] = cur_val;
        cur += add;

        if (is_loop) {
            if (cur >= loop_end_) {
                cur = loop_begin_ + fmod(cur - loop_end_, loop_size);
            }
        }
    }

    return result;
}

std::vector<float> Square::Render(const Note& note, int sampling_rate) {
    std::vector<float> result(note.duration_samples + release_);
    float duty_new = (duty_ / 100.0f) * 2.0f * kPI;

    float phase = 0.0f;
    float add_phase = (2.0f * kPI * note.frequency) / sampling_rate;

    float dummy_val = 0;
    for (size_t i = 0; i < note.duration_samples + release_; ++i) {
        dummy_val = (phase < duty_new ? 1.0f : -1.0f);

        dummy_val *= AttackRelaseCoef(i, note.duration_samples);
        dummy_val *= (note.velocity / 100.0f);

        result[i] = dummy_val;

        phase += add_phase;

        if (phase > 2.0f * kPI) {
            phase -= 2.0f * kPI;
        }
    }

    return result;
}

std::vector<float> Sine::Render(const Note& note, int sampling_rate) {
    std::vector<float> result(note.duration_samples + release_);

    float phase = 0.0f;
    float add_phase = (2.0f * kPI * note.frequency) / sampling_rate;

    float dummy_val = 0;
    for (size_t i = 0; i < note.duration_samples + release_; ++i) {

        dummy_val = std::sin(phase);
        dummy_val *= AttackRelaseCoef(i, note.duration_samples);
        dummy_val *= (note.velocity / 100.0f);

        result[i] = dummy_val;
        
        phase += add_phase;

        if (phase > 2.0f * kPI) {
            phase -= 2.0f * kPI;
        }
    }

    return result; 
}

std::vector<float> Triangle::Render(const Note& note, int sampling_rate) {
    std::vector<float> result(note.duration_samples + release_);

    float phase = 0.0f;
    float add_phase = (2.0f * kPI * note.frequency) / sampling_rate;

    float dummy_val = 0;
    for (size_t i = 0; i < note.duration_samples + release_; ++i) {

        if (phase < kPI) {
            dummy_val = -1.0f + (2.0f / kPI) * phase;
        } else {
            dummy_val = 3.0f - (2.0f / kPI) * phase;
        }

        dummy_val *= AttackRelaseCoef(i, note.duration_samples);
        dummy_val *= (note.velocity / 100.0f);

        result[i] = dummy_val;
        
        phase += add_phase;

        if (phase > 2.0f * kPI) {
            phase -= 2.0f * kPI;
        }
    }

    return result;
}