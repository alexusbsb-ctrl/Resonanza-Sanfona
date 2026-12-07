#include "PluginEditor.h"

ResonanzSanfonaEditor::ResonanzSanfonaEditor (ResonanzSanfonaProcessor& p) : AudioProcessorEditor (&p), proc (p) {
    const char* ids[]   = { "bellows", "detune", "air", "body", "attack", "release", "volume", "ceiling" };
    const char* names[] = { "Fole", "Musette", "Ar", "Corpo", "Ataque", "Release", "Volume", "Teto" };
    for (int i = 0; i < 8; ++i) {
        auto k = std::make_unique<Knob>();
        k->s.setSliderStyle (juce::Slider::RotaryVerticalDrag);
        k->s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 18);
        k->s.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffc8a24a));
        k->l.setText (names[i], juce::dontSendNotification);
        k->l.setJustificationType (juce::Justification::centred);
        addAndMakeVisible (k->s); addAndMakeVisible (k->l);
        k->a = std::make_unique<SA> (proc.apvts, ids[i], k->s);
        knobs.push_back (std::move (k));
    }
    reg.addItemList ({ "Bandoneon", "Master", "Musette", "Clarinete", "Piccolo" }, 1);
    addAndMakeVisible (reg); addAndMakeVisible (lim);
    regA = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, "register", reg);
    limA = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, "limiter", lim);
    setSize (720, 340);
}

void ResonanzSanfonaEditor::paint (juce::Graphics& g) {
    g.fillAll (juce::Colour (0xff2a0f12));
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff6b1a22), 0, 0, juce::Colour (0xff1a0709), 0, (float) getHeight(), false));
    g.fillRect (getLocalBounds());
    g.setColour (juce::Colour (0xffc8a24a));
    for (int x = 20; x < getWidth() - 20; x += 14) g.drawLine ((float) x, 70.f, (float) x + 7, 82.f, 1.0f); // pregas do fole
    g.setFont (juce::FontOptions (28.0f, juce::Font::bold));
    g.drawText ("Resonanz Sanfona", 20, 14, 400, 40, juce::Justification::left);
    g.setFont (juce::FontOptions (13.0f));
    g.drawText ("Physical Modeling Accordion", 20, 44, 400, 20, juce::Justification::left);
}

void ResonanzSanfonaEditor::resized() {
    reg.setBounds (getWidth() - 220, 20, 120, 26);
    lim.setBounds (getWidth() - 90, 20, 80, 26);
    int w = (getWidth() - 40) / 4, h = 120;
    for (int i = 0; i < (int) knobs.size(); ++i) {
        int x = 20 + (i % 4) * w, y = 95 + (i / 4) * (h + 5);
        knobs[(size_t) i]->l.setBounds (x, y, w, 18);
        knobs[(size_t) i]->s.setBounds (x, y + 18, w, h - 18);
    }
}
