#pragma once
#include "PluginProcessor.h"

class ResonanzSanfonaEditor : public juce::AudioProcessorEditor {
public:
    explicit ResonanzSanfonaEditor (ResonanzSanfonaProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;
private:
    using SA = juce::AudioProcessorValueTreeState::SliderAttachment;
    struct Knob { juce::Slider s; juce::Label l; std::unique_ptr<SA> a; };
    ResonanzSanfonaProcessor& proc;
    std::vector<std::unique_ptr<Knob>> knobs;
    juce::ComboBox reg; std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> regA;
    juce::ToggleButton lim { "Limiter" }; std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> limA;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ResonanzSanfonaEditor)
};
