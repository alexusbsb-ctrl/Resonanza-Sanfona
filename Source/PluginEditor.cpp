#include "PluginEditor.h"

static const char* kIds[8]   = { "bellows", "musette", "bright", "body", "attack", "release", "reverb", "volume" };
static const char* kNames[8] = { "Fole", "Musette", "Brilho", "Corpo", "Ataque", "Soltura", "Reverb", "Volume" };

ResonanzEditor::ResonanzEditor (ResonanzProcessor& p)
  : AudioProcessorEditor (p), proc (p),
    keyboard (p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard) {
  setLookAndFeel (&lnf);
  for (size_t i = 0; i < knobs.size(); ++i) {
    auto& k = knobs[i];
    k.slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    k.slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 16);
    k.slider.setColour (juce::Slider::rotarySliderOutlineColourId, Colours_::gold);
    k.label.setText (kNames[i], juce::dontSendNotification);
    k.label.setJustificationType (juce::Justification::centred);
    k.label.setColour (juce::Label::textColourId, Colours_::gold);
    addAndMakeVisible (k.slider); addAndMakeVisible (k.label);
    k.att = std::make_unique<SA> (proc.apvts, kIds[i], k.slider);
  }
  regBox.addItemList (proc.apvts.getParameter ("register")->getAllValueStrings(), 1);
  addAndMakeVisible (regBox);
  regAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, "register", regBox);
  regLabel.setText ("Registro", juce::dontSendNotification);
  regLabel.setColour (juce::Label::textColourId, Colours_::gold);
  addAndMakeVisible (regLabel);
  keyboard.setAvailableRange (29, 96);
  keyboard.setLowestVisibleKey (48);
  keyboard.setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId, Colours_::gold.withAlpha (0.7f));
  keyboard.setColour (juce::MidiKeyboardComponent::whiteNoteColourId, Colours_::pearl);
  addAndMakeVisible (keyboard);
  setSize (900, 460);
}

ResonanzEditor::~ResonanzEditor() { setLookAndFeel (nullptr); }

void ResonanzEditor::paint (juce::Graphics& g) {
  g.setGradientFill (juce::ColourGradient (Colours_::wood, 0, 0, Colours_::woodDark, 0, (float) getHeight(), false));
  g.fillAll();
  // bellows pleats decoration
  g.setColour (Colours_::woodDark.withAlpha (0.6f));
  for (int x = 0; x < getWidth(); x += 18) g.drawVerticalLine (x, 70.f, 100.f);
  g.setColour (Colours_::gold);
  g.drawRect (getLocalBounds().reduced (6), 2);
  g.setFont (juce::FontOptions (34.f, juce::Font::bold));
  g.drawText ("Resonanz Sanfona", 24, 14, 500, 44, juce::Justification::centredLeft);
  g.setColour (Colours_::pearl.withAlpha (0.7f));
  g.setFont (juce::FontOptions (13.f));
  g.drawText ("Physical Modeling Accordion", 26, 52, 400, 18, juce::Justification::centredLeft);
}

void ResonanzEditor::resized() {
  auto b = getLocalBounds().reduced (16);
  auto top = b.removeFromTop (90);
  auto reg = top.removeFromRight (220).withTrimmedTop (20);
  regLabel.setBounds (reg.removeFromTop (20));
  regBox.setBounds (reg.removeFromTop (30));
  b.removeFromTop (10);
  auto row = b.removeFromTop (170);
  const int w = row.getWidth() / (int) knobs.size();
  for (auto& k : knobs) {
    auto cell = row.removeFromLeft (w);
    k.label.setBounds (cell.removeFromTop (20));
    k.slider.setBounds (cell.reduced (4));
  }
  b.removeFromTop (10);
  keyboard.setBounds (b);
}
