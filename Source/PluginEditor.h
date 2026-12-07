#pragma once
#include <JuceHeader.h>
class ResonanzSanfonaProcessor;

class ResonanzSanfonaEditor : public juce::AudioProcessorEditor
{
public:
    explicit ResonanzSanfonaEditor (ResonanzSanfonaProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;
private:
    juce::GenericAudioProcessorEditor generic;
};
