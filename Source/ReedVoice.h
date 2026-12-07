#pragma once
#include <JuceHeader.h>
#include <array>

struct SanfonaParams
{
    int   registro = 0;     // 0=8', 1=16'+8', 2=8'+4', 3=Musette
    float musette = 15.0f;  // cents
    float pressure = 0.8f, attack = 0.03f, release = 0.15f, noise = 0.1f, brightness = 0.6f;
    float bellows = 1.0f;   // CC1/CC11
};

class SanfonaSound : public juce::SynthesiserSound
{
public:
    bool appliesToNote (int) override { return true; }
    bool appliesToChannel (int) override { return true; }
};

// Palheta livre: massa-mola amortecida excitada por fluxo de ar (Bernoulli simplificado),
// acoplada a uma guia de onda curta (célula da palheta) com filtro de perda.
struct FreeReed
{
    float x = 0, v = 0;           // deslocamento/velocidade
    float omega = 0, damping = 0; // rad/amostra
    std::array<float, 2048> line {};
    int writeIdx = 0; float delaySamples = 10.0f, lpState = 0.0f;

    void setup (double sr, double hz)
    {
        omega = (float) (juce::MathConstants<double>::twoPi * hz / sr);
        damping = 0.0025f + 0.00001f * (float) hz / 100.0f;
        delaySamples = juce::jlimit (2.0f, 2000.0f, (float) (sr / hz) * 0.5f);
        reset();
    }
    void reset() { x = 0.0001f; v = 0; line.fill (0); lpState = 0; writeIdx = 0; }

    float tick (float pressure, float bright)
    {
        // leitura fracionária da guia de onda (pressão refletida)
        float rp = (float) writeIdx - delaySamples; while (rp < 0) rp += (float) line.size();
        int i0 = (int) rp; float fr = rp - (float) i0;
        float refl = line[(size_t) i0] * (1 - fr) + line[(size_t) ((i0 + 1) % (int) line.size())] * fr;

        float dp = pressure - 0.5f * refl;                // diferença de pressão sobre a palheta
        float force = dp * 0.6f * omega * omega;
        // integração semi-implícita
        v += force - omega * omega * x - 2.0f * damping * omega * v;
        v = juce::jlimit (-2.0f, 2.0f, v);
        x += v;
        x = juce::jlimit (-1.0f, 1.0f, x);

        // abertura (fecha quando a palheta passa pela fenda) -> fluxo não-linear
        float opening = juce::jmax (0.0f, 0.6f + x);
        float flow = opening * std::sqrt (std::abs (dp) + 1.0e-6f) * (dp >= 0 ? 1.0f : -1.0f);

        // perda/brilho na célula
        float g = 0.15f + 0.8f * bright;
        lpState += g * (flow - lpState);
        line[(size_t) writeIdx] = juce::jlimit (-4.0f, 4.0f, lpState * 0.9f);
        writeIdx = (writeIdx + 1) % (int) line.size();
        if (! std::isfinite (x) || ! std::isfinite (v)) reset();
        return flow - lpState * 0.3f;
    }
};

class SanfonaVoice : public juce::SynthesiserVoice
{
public:
    explicit SanfonaVoice (const SanfonaParams& p) : params (p) {}
    bool canPlaySound (juce::SynthesiserSound* s) override { return dynamic_cast<SanfonaSound*> (s) != nullptr; }
    void startNote (int note, float vel, juce::SynthesiserSound*, int) override;
    void stopNote (float, bool allowTail) override;
    void pitchWheelMoved (int) override {}
    void controllerMoved (int, int) override {}
    void renderNextBlock (juce::AudioBuffer<float>&, int start, int num) override;
    void resetState();
private:
    const SanfonaParams& params;
    std::array<FreeReed, 3> reeds;
    std::array<float, 3> reedGain { 1, 0, 0 };
    int numReeds = 1;
    juce::ADSR env;
    float velocity = 0, noiseLp = 0, dcX = 0, dcY = 0;
    juce::Random rng;
};
