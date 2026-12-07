#pragma once
#include "PluginProcessor.h"
#include "LookAndFeel.h"

class ResonanzEditor : public juce::AudioProcessorEditor {
public:
  explicit ResonanzEditor (ResonanzProcessor&);
  ~ResonanzEditor() override;
  void paint (juce::Graphics&) override;
  void resized() override;
private:
  using SA = juce::AudioProcessorValueTreeState::SliderAttachment;
  struct Knob { juce::Slider slider; juce::Label label; std::unique_ptr<SA> att; };
  ResonanzProcessor& proc;
  ResonanzLookAndFeel lnf;
  std::array<Knob, 8> knobs;
  juce::ComboBox regBox;
  juce::Label regLabel;
  std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> regAtt;
  juce::MidiKeyboardComponent keyboard;
};
