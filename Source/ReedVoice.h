#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include "Registers.h"

struct VoiceParams {
  float bellows = 0.8f, musetteCents = 15.f, brightness = 0.6f, attack = 0.06f, release = 0.25f;
  float expression = 1.f;
  int reg = 1;
};

struct ReedSound : juce::SynthesiserSound {
  bool appliesToNote (int) override { return true; }
  bool appliesToChannel (int) override { return true; }
};

// Free reed physical model: self-excited mass-spring-damper driven by bellows pressure,
// output = volume flow through the nonlinear reed opening.
class FreeReed {
public:
  void start (double freqHz, double sampleRate);
  float tick (float pressure, float brightness);
private:
  double x = 0, v = 0, w = 0, dt = 0, xPrev = 0, lp = 0;
};

class ReedVoice : public juce::SynthesiserVoice {
public:
  explicit ReedVoice (const VoiceParams& p) : params (p) {}
  bool canPlaySound (juce::SynthesiserSound* s) override { return dynamic_cast<ReedSound*> (s) != nullptr; }
  void startNote (int note, float velocity, juce::SynthesiserSound*, int) override;
  void stopNote (float, bool allowTailOff) override;
  void pitchWheelMoved (int) override {}
  void controllerMoved (int, int) override {}
  void renderNextBlock (juce::AudioBuffer<float>&, int start, int num) override;
private:
  const VoiceParams& params;
  std::array<FreeReed, 4> reeds;
  int activeReg = 0;
  float velocity = 0, pressure = 0, target = 0;
  bool releasing = false;
};
