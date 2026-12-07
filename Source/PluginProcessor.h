#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include "ReedVoice.h"

class ResonanzProcessor : public juce::AudioProcessor {
public:
  ResonanzProcessor();
  void prepareToPlay (double, int) override;
  void releaseResources() override {}
  bool isBusesLayoutSupported (const BusesLayout&) const override;
  void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
  juce::AudioProcessorEditor* createEditor() override;
  bool hasEditor() const override { return true; }
  const juce::String getName() const override { return "Resonanz Sanfona"; }
  bool acceptsMidi() const override { return true; }
  bool producesMidi() const override { return false; }
  double getTailLengthSeconds() const override { return 2.0; }
  int getNumPrograms() override { return 1; }
  int getCurrentProgram() override { return 0; }
  void setCurrentProgram (int) override {}
  const juce::String getProgramName (int) override { return {}; }
  void changeProgramName (int, const juce::String&) override {}
  void getStateInformation (juce::MemoryBlock&) override;
  void setStateInformation (const void*, int) override;

  juce::AudioProcessorValueTreeState apvts;
  juce::MidiKeyboardState keyboardState;
private:
  static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
  void updateBody();
  juce::Synthesiser synth;
  VoiceParams vp;
  using Filter = juce::dsp::IIR::Filter<float>;
  std::array<std::array<Filter, 3>, 2> body;
  juce::Reverb reverb;
  juce::LinearSmoothedValue<float> gainSm;
  float lastBody = -1.f;
  double sr = 44100.0;
};
