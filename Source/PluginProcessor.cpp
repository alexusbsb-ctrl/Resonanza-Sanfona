#include "PluginProcessor.h"
#include "PluginEditor.h"

ResonanzProcessor::ResonanzProcessor()
  : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
    apvts (*this, nullptr, "PARAMS", createLayout()) {
  for (int i = 0; i < 16; ++i) synth.addVoice (new ReedVoice (vp));
  synth.addSound (new ReedSound());
}

juce::AudioProcessorValueTreeState::ParameterLayout ResonanzProcessor::createLayout() {
  using P = juce::AudioParameterFloat; using R = juce::NormalisableRange<float>;
  juce::AudioProcessorValueTreeState::ParameterLayout l;
  juce::StringArray regs; for (auto& r : kRegisters) regs.add (r.name);
  l.add (std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "register", 1 }, "Registro", regs, 1));
  l.add (std::make_unique<P> (juce::ParameterID { "bellows", 1 }, "Fole", R (0.f, 1.f), 0.8f));
  l.add (std::make_unique<P> (juce::ParameterID { "musette", 1 }, "Musette", R (0.f, 40.f), 15.f));
  l.add (std::make_unique<P> (juce::ParameterID { "bright", 1 }, "Brilho", R (0.f, 1.f), 0.6f));
  l.add (std::make_unique<P> (juce::ParameterID { "body", 1 }, "Corpo", R (0.f, 1.f), 0.5f));
  l.add (std::make_unique<P> (juce::ParameterID { "attack", 1 }, "Ataque", R (0.002f, 0.5f, 0.f, 0.4f), 0.05f));
  l.add (std::make_unique<P> (juce::ParameterID { "release", 1 }, "Soltura", R (0.01f, 2.f, 0.f, 0.4f), 0.25f));
  l.add (std::make_unique<P> (juce::ParameterID { "reverb", 1 }, "Reverb", R (0.f, 1.f), 0.25f));
  l.add (std::make_unique<P> (juce::ParameterID { "volume", 1 }, "Volume", R (0.f, 1.f), 0.7f));
  return l;
}

void ResonanzProcessor::prepareToPlay (double sampleRate, int block) {
  sr = sampleRate;
  synth.setCurrentPlaybackSampleRate (sampleRate);
  juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) block, 1 };
  for (auto& ch : body) for (auto& f : ch) { f.prepare (spec); f.reset(); }
  reverb.setSampleRate (sampleRate);
  gainSm.reset (sampleRate, 0.05);
  lastBody = -1.f;
}

bool ResonanzProcessor::isBusesLayoutSupported (const BusesLayout& l) const {
  return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
      || l.getMainOutputChannelSet() == juce::AudioChannelSet::mono();
}

void ResonanzProcessor::updateBody() {
  const float b = apvts.getRawParameterValue ("body")->load();
  if (std::abs (b - lastBody) < 1.0e-3f) return;
  lastBody = b;
  // Reed chamber / wooden body formants
  const float freqs[3] = { 280.f, 1150.f, 3100.f };
  const float qs[3] = { 1.2f, 2.0f, 2.5f };
  for (auto& ch : body)
    for (int i = 0; i < 3; ++i)
      *ch[(size_t) i].coefficients = *juce::dsp::IIR::Coefficients<float>::makePeakFilter (sr, freqs[i], qs[i], juce::Decibels::decibelsToGain (b * 9.f));
}

void ResonanzProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) {
  juce::ScopedNoDenormals nd;
  buffer.clear();
  for (const auto m : midi) {
    const auto msg = m.getMessage();
    if (msg.isController() && (msg.getControllerNumber() == 1 || msg.getControllerNumber() == 11))
      vp.expression = 0.15f + 0.85f * (float) msg.getControllerValue() / 127.f;
  }
  keyboardState.processNextMidiBuffer (midi, 0, buffer.getNumSamples(), true);
  vp.reg = (int) apvts.getRawParameterValue ("register")->load();
  vp.bellows = apvts.getRawParameterValue ("bellows")->load();
  vp.musetteCents = apvts.getRawParameterValue ("musette")->load();
  vp.brightness = apvts.getRawParameterValue ("bright")->load();
  vp.attack = apvts.getRawParameterValue ("attack")->load();
  vp.release = apvts.getRawParameterValue ("release")->load();
  synth.renderNextBlock (buffer, midi, 0, buffer.getNumSamples());

  updateBody();
  for (int c = 0; c < buffer.getNumChannels() && c < 2; ++c) {
    auto* d = buffer.getWritePointer (c);
    for (int s = 0; s < buffer.getNumSamples(); ++s) {
      float y = d[s];
      for (auto& f : body[(size_t) c]) y = f.processSample (y);
      d[s] = std::tanh (y);
    }
  }
  juce::Reverb::Parameters rp;
  const float rv = apvts.getRawParameterValue ("reverb")->load();
  rp.roomSize = 0.55f; rp.damping = 0.5f; rp.wetLevel = rv * 0.5f; rp.dryLevel = 1.f - rv * 0.3f; rp.width = 1.f;
  reverb.setParameters (rp);
  if (buffer.getNumChannels() >= 2) reverb.processStereo (buffer.getWritePointer (0), buffer.getWritePointer (1), buffer.getNumSamples());
  else reverb.processMono (buffer.getWritePointer (0), buffer.getNumSamples());
  gainSm.setTargetValue (apvts.getRawParameterValue ("volume")->load());
  gainSm.applyGain (buffer, buffer.getNumSamples());
}

void ResonanzProcessor::getStateInformation (juce::MemoryBlock& data) {
  if (auto xml = apvts.copyState().createXml()) copyXmlToBinary (*xml, data);
}
void ResonanzProcessor::setStateInformation (const void* data, int size) {
  if (auto xml = getXmlFromBinary (data, size)) apvts.replaceState (juce::ValueTree::fromXml (*xml));
}
juce::AudioProcessorEditor* ResonanzProcessor::createEditor() { return new ResonanzEditor (*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new ResonanzProcessor(); }
