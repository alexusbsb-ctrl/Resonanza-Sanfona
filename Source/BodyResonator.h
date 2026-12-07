#pragma once
#include <JuceHeader.h>
#include <array>

// Banco de ressonadores (formantes da caixa da sanfona) em paralelo.
class BodyResonator
{
public:
    void prepare (double sr)
    {
        static constexpr float freqs[kBands] = { 220.0f, 480.0f, 950.0f, 1700.0f, 2900.0f };
        static constexpr float qs[kBands]    = { 2.5f, 3.0f, 3.5f, 4.0f, 3.0f };
        for (int i = 0; i < kBands; ++i)
            for (auto& f : filters[(size_t) i])
            {
                f.coefficients = juce::dsp::IIR::Coefficients<float>::makeBandPass (sr, freqs[i], qs[i]);
                f.reset();
            }
    }
    void reset() { for (auto& b : filters) for (auto& f : b) f.reset(); }
    float process (int ch, float x, float amount)
    {
        float y = 0.0f;
        for (int i = 0; i < kBands; ++i) y += filters[(size_t) i][(size_t) (ch & 1)].processSample (x);
        return x * (1.0f - 0.5f * amount) + y * amount * 0.8f;
    }
private:
    static constexpr int kBands = 5;
    std::array<std::array<juce::dsp::IIR::Filter<float>, 2>, kBands> filters;
};
