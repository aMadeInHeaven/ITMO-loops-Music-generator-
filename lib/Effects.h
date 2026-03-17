#pragma once

#include <vector>
#include <cstdint>

const float kPI = 3.141592653589793f;
const int kSamplingRate = 44100;

class Effect {
public:
    virtual ~Effect() = default;

    virtual void ApplyEffect(std::vector<float>& data, int sampling_rate) = 0;
};

class Gain final : public Effect {
public:
    Gain(float gain);

    void ApplyEffect(std::vector<float>& data, int sampling_rate) override;
private:
    float gain_;
};

class Echo final : public Effect {
public:
    Echo(float delay, float decay);

    void ApplyEffect(std::vector<float>& data, int sampling_rate) override;
private:
    float delay_;
    float decay_;
};

class Tremolo final : public Effect {
public:
    Tremolo(float freq, float depth);

    void ApplyEffect(std::vector<float>& data, int sampling_rate) override;
private:
    float freq_;
    float depth_;
};
