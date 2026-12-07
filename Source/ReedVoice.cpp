#include "ReedVoice.h"

void SanfonaVoice::startNote (int note, float vel, juce::SynthesiserSound*, int)
{
    const double sr = getSampleRate();
    const double f = juce::MidiMessage::getMidiNoteInHertz (note);
    const double c = std::pow (2.0, params.musette / 1200.0);
    switch (params.registro)
    {
        case 1:  numReeds = 2; reeds[0].setup (sr, f); reeds[1].setup (sr, f * 0.5); reedGain = { 0.7f, 0.6f, 0 }; break;
        case 2:  numReeds = 2; reeds[0].setup (sr, f); reeds[1].setup (sr, f * 2.0); reedGain = { 0.7f, 0.45f, 0 }; break;
        case 3:  numReeds = 3; reeds[0].setup (sr, f); reeds[1].setup (sr, f * c); reeds[2].setup (sr, f / c); reedGain = { 0.5f, 0.45f, 0.45f }; break;
        default: numReeds = 1; reeds[0].setup (sr, f); reedGain = { 1, 0, 0 }; break;
    }
    velocity = 0.4f + 0.6f * vel;
    env.setSampleRate (sr);
    env.setParameters ({ params.attack, 0.1f, 0.9f, params.release });
    env.noteOn();
}

void SanfonaVoice::stopNote (float, bool allowTail)
{
    if (allowTail) env.noteOff();
    else { env.reset(); clearCurrentNote(); }
}

void SanfonaVoice::resetState()
{
    for (auto& r : reeds) r.reset();
    noiseLp = dcX = dcY = 0; env.reset(); clearCurrentNote();
}

void SanfonaVoice::renderNextBlock (juce::AudioBuffer<float>& out, int start, int num)
{
    if (! isVoiceActive()) return;
    for (int i = 0; i < num; ++i)
    {
        const float e = env.getNextSample();
        const float p = e * params.pressure * params.bellows * velocity;
        float s = 0;
        for (int r = 0; r < numReeds; ++r) s += reedGain[(size_t) r] * reeds[(size_t) r].tick (p, params.brightness);
        noiseLp += 0.2f * ((rng.nextFloat() * 2 - 1) - noiseLp);
        s += noiseLp * params.noise * p * 0.5f;
        // bloqueio DC
        float y = s - dcX + 0.995f * dcY; dcX = s; dcY = y;
        y *= 0.25f;
        if (! std::isfinite (y)) { y = 0; resetState(); return; }
        for (int ch = 0; ch < out.getNumChannels(); ++ch) out.addSample (ch, start + i, y);
        if (! env.isActive()) { clearCurrentNote(); break; }
    }
}
