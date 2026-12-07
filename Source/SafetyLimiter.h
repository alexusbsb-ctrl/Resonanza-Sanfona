#pragma once
#include <JuceHeader.h>
#include <cmath>
#include <vector>

// Proteção de saída: NaN/Inf -> 0, flush de denormals, limiter de pico com look-ahead e clipper suave.
class SafetyLimiter
{
public:
    void prepare (double sr, int channels)
    {
        sampleRate = sr;
        lookahead = juce::jmax (1, (int) (sr * 0.002)); // 2 ms
        delay.assign ((size_t) channels, std::vector<float> ((size_t) lookahead, 0.0f));
        writePos = 0; envelope = 1.0f;
        attackCoef  = std::exp (-1.0f / (float) (sr * 0.0005));
        releaseCoef = std::exp (-1.0f / (float) (sr * 0.080));
    }
    void reset() { for (auto& d : delay) std::fill (d.begin(), d.end(), 0.0f); envelope = 1.0f; }

    // Retorna true se encontrou NaN/Inf (para o chamador resetar o estado das vozes).
    static bool sanitize (juce::AudioBuffer<float>& b)
    {
        bool bad = false;
        for (int c = 0; c < b.getNumChannels(); ++c)
        {
            auto* d = b.getWritePointer (c);
            for (int i = 0; i < b.getNumSamples(); ++i)
            {
                float x = d[i];
                if (! std::isfinite (x)) { x = 0.0f; bad = true; }
                else if (std::abs (x) < 1.0e-15f) x = 0.0f;
                d[i] = x;
            }
        }
        return bad;
    }

    void process (juce::AudioBuffer<float>& b, bool limiterOn, float ceilingDb)
    {
        const float ceiling = juce::Decibels::decibelsToGain (ceilingDb);
        const int nch = juce::jmin (b.getNumChannels(), (int) delay.size());
        for (int i = 0; i < b.getNumSamples(); ++i)
        {
            float peak = 0.0f;
            for (int c = 0; c < nch; ++c) peak = juce::jmax (peak, std::abs (b.getSample (c, i)));
            float target = (limiterOn && peak > ceiling) ? ceiling / peak : 1.0f;
            envelope = target < envelope ? target + attackCoef * (envelope - target)
                                         : target + releaseCoef * (envelope - target);
            if (envelope < 1.0e-6f) envelope = 1.0e-6f;
            for (int c = 0; c < nch; ++c)
            {
                auto& d = delay[(size_t) c];
                float delayed = d[(size_t) writePos];
                d[(size_t) writePos] = b.getSample (c, i);
                float y = limiterOn ? delayed * envelope : b.getSample (c, i);
                // clipper suave + teto rígido em 0 dBFS
                y = ceiling * std::tanh (y / juce::jmax (ceiling, 1.0e-4f));
                y = juce::jlimit (-1.0f, 1.0f, y);
                if (! std::isfinite (y)) y = 0.0f;
                b.setSample (c, i, y);
            }
            writePos = (writePos + 1) % lookahead;
        }
        for (int c = nch; c < b.getNumChannels(); ++c) b.clear (c, 0, b.getNumSamples());
    }
    int getLatency() const { return lookahead; }
private:
    double sampleRate = 44100.0;
    int lookahead = 1, writePos = 0;
    std::vector<std::vector<float>> delay;
    float envelope = 1.0f, attackCoef = 0.0f, releaseCoef = 0.0f;
};
