#include <vector>
#include <cstddef>
#include <cmath>

#include "Effects.h"

Gain::Gain(float gain) :
    Effect(),
    gain_(gain) {}

Echo::Echo(float delay, float decay) :
    Effect(),
    delay_(delay),
    decay_(decay) {}

Tremolo::Tremolo(float freq, float depth) :
    Effect(),
    freq_(freq),
    depth_(depth) {}

void Gain::ApplyEffect(std::vector<float>& data, int sampling_rate) {
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] *= gain_;
    }
}

void Echo::ApplyEffect(std::vector<float>& data, int sampling_rate) {
    int delay_samples = int(delay_ * sampling_rate);
    data.resize(data.size() + delay_samples);
    /* считает вперед - не оч правильно
    for (size_t i = 0; i < data.size() - delay_samples; ++i) {
        data[i + delay_samples] += data[i] * decay;
    }*/

    for (size_t i = delay_samples; i < data.size(); ++i) {
        data[i] += data[i - delay_samples] * decay_;
    }
}

void Tremolo::ApplyEffect(std::vector<float>& data, int sampling_rate) {
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] *= (1.0f - depth_ + depth_ * std::sin(2 * kPI * freq_ * i / sampling_rate));
    }
}