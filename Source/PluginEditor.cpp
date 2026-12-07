#include "PluginEditor.h"
#include "PluginProcessor.h"

ResonanzSanfonaEditor::ResonanzSanfonaEditor (ResonanzSanfonaProcessor& p)
    : AudioProcessorEditor (p), generic (p)
{
    addAndMakeVisible (generic);
    setSize (520, 480);
}
void ResonanzSanfonaEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff2a1712));
    g.setColour (juce::Colour (0xffe8c07a));
    g.setFont (juce::FontOptions (22.0f, juce::Font::bold));
    g.drawText ("RESONANZ SANFONA", getLocalBounds().removeFromTop (44), juce::Justification::centred);
}
void ResonanzSanfonaEditor::resized() { generic.setBounds (getLocalBounds().withTrimmedTop (44)); }
