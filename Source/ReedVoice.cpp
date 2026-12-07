#include "ReedVoice.h"
#include <cmath>

void FreeReed::start (double f, double sr) {
  w = juce::MathConstants<double>::twoPi * juce::jmin (f, sr * 0.2);
  dt = 1.0 / sr;
  x = 1.0e-3; v = 0; xPrev = 0; lp = 0;
}

float FreeReed::tick (float p, float bright) {
  // Van der Pol style negative damping supplied by airflow; amplitude grows with pressure.
  const double gain = 0.12 * p;
  const double damp = 0.02 - gain * (1.0 - x * x / 0.25);
  const double acc = -w * w * x - 2.0 * damp * w * v;
  v += acc * dt;           // semi-implicit Euler (stable for w*dt < 2)
  x += v * dt;
  x = juce::jlimit (-1.0, 1.0, x);
  // Nonlinear opening: flow only when reed is open, ~ opening^1.5 * sqrt(pressure)
  const double open = juce::jmax (0.0, 0.15 + x);
  double flow = std::pow (open, 1.5) * std::sqrt (juce::jmax (0.0f, p));
  const double dflow = flow - xPrev; xPrev = flow;     // radiated ~ derivative of flow
  const double c = 0.05 + 0.9 * bright;
  lp += c * (dflow * 40.0 - lp);
  return (float) lp;
}

void ReedVoice::startNote (int note, float vel, juce::SynthesiserSound*, int) {
  activeReg = juce::jlimit (0, (int) kRegisters.size() - 1, params.reg);
  const auto& r = kRegisters[(size_t) activeReg];
  for (int i = 0; i < r.count; ++i) {
    const auto& d = r.reeds[(size_t) i];
    const double cents = d.detuneSign * params.musetteCents;
    const double f = juce::MidiMessage::getMidiNoteInHertz (note) * std::pow (2.0, (d.semitones + cents / 100.0) / 12.0);
    reeds[(size_t) i].start (f, getSampleRate());
  }
  velocity = vel; releasing = false; pressure = 0;
}

void ReedVoice::stopNote (float, bool allowTailOff) {
  if (allowTailOff) releasing = true;
  else { clearCurrentNote(); pressure = 0; }
}

void ReedVoice::renderNextBlock (juce::AudioBuffer<float>& out, int start, int num) {
  if (! isVoiceActive()) return;
  const auto& r = kRegisters[(size_t) activeReg];
  const float sr = (float) getSampleRate();
  const float aCoef = 1.f - std::exp (-1.f / (juce::jmax (0.002f, params.attack) * sr));
  const float rCoef = 1.f - std::exp (-1.f / (juce::jmax (0.01f, params.release) * sr));
  const float bright = juce::jlimit (0.f, 1.f, params.brightness * r.brightness + 0.1f);
  for (int s = 0; s < num; ++s) {
    target = releasing ? 0.f : (0.3f + 0.7f * velocity) * params.bellows * params.expression;
    pressure += (target - pressure) * (releasing ? rCoef : aCoef);
    float y = 0;
    for (int i = 0; i < r.count; ++i)
      y += reeds[(size_t) i].tick (pressure, bright) * r.reeds[(size_t) i].gain;
    y *= 0.25f;
    for (int c = 0; c < out.getNumChannels(); ++c) out.addSample (c, start + s, y);
    if (releasing && pressure < 1.0e-4f) { clearCurrentNote(); break; }
  }
}
