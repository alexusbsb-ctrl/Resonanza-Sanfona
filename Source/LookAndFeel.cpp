#include "LookAndFeel.h"
ResonanzLookAndFeel::ResonanzLookAndFeel() {
  setColour (juce::Slider::textBoxTextColourId, Colours_::pearl);
  setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
  setColour (juce::Label::textColourId, Colours_::pearl);
  setColour (juce::ComboBox::backgroundColourId, Colours_::woodDark);
  setColour (juce::ComboBox::textColourId, Colours_::pearl);
  setColour (juce::ComboBox::outlineColourId, Colours_::gold);
  setColour (juce::ComboBox::arrowColourId, Colours_::gold);
  setColour (juce::PopupMenu::backgroundColourId, Colours_::woodDark);
  setColour (juce::PopupMenu::textColourId, Colours_::pearl);
  setColour (juce::PopupMenu::highlightedBackgroundColourId, Colours_::gold);
}
void ResonanzLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, juce::Slider&) {
  auto b = juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h).reduced (6.f);
  const float r = juce::jmin (b.getWidth(), b.getHeight()) / 2.f;
  const auto c = b.getCentre();
  g.setGradientFill (juce::ColourGradient (Colours_::pearl, c.x - r * 0.4f, c.y - r * 0.5f, juce::Colour (0xffb9ad9a), c.x + r, c.y + r, true));
  g.fillEllipse (c.x - r * 0.78f, c.y - r * 0.78f, r * 1.56f, r * 1.56f);
  g.setColour (Colours_::gold); g.drawEllipse (c.x - r * 0.78f, c.y - r * 0.78f, r * 1.56f, r * 1.56f, 2.f);
  juce::Path arc; arc.addCentredArc (c.x, c.y, r * 0.95f, r * 0.95f, 0.f, a0, a0 + pos * (a1 - a0), true);
  g.strokePath (arc, juce::PathStrokeType (3.f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
  const float a = a0 + pos * (a1 - a0);
  juce::Path p; p.addRoundedRectangle (-2.f, -r * 0.7f, 4.f, r * 0.4f, 2.f);
  g.setColour (Colours_::woodDark);
  g.fillPath (p, juce::AffineTransform::rotation (a).translated (c.x, c.y));
}
