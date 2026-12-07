#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
namespace Colours_ {
  const juce::Colour wood { 0xff3a1f14 }, woodDark { 0xff1e0f09 }, gold { 0xffd4a64a }, pearl { 0xfff3ece0 };
}
class ResonanzLookAndFeel : public juce::LookAndFeel_V4 {
public:
  ResonanzLookAndFeel();
  void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos, float a0, float a1, juce::Slider&) override;
};
