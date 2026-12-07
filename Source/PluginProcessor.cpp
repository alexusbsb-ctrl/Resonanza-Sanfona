#include "PluginProcessor.h"
#include "PluginEditor.h"

ResonanzSanfonaProcessor::ResonanzSanfonaProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createLayout())
{
    for (int i = 0; i < 16; ++i) synth.addVoice (new SanfonaVoice (params));
    synth.addSound (new SanfonaSound());
}

juce::AudioProcessorValueTreeState::ParameterLayout ResonanzSanfonaProcessor::createLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    p.push_back (std::make_unique<AudioParameterChoice> (ParameterID { "registro", 1 }, "Registro", StringArray { "8'", "16' + 8'", "8' + 4'", "Musette" }, 3));
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "musette", 1 }, "Musette (cents)", NormalisableRange<float> (0.f, 40.f), 15.f));
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "pressure", 1 }, "Pressao do fole", NormalisableRange<float> (0.1f, 1.5f), 0.8f));
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "attack", 1 }, "Ataque do fole (s)", NormalisableRange<float> (0.001f, 1.f, 0.f, 0.4f), 0.03f));
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "release", 1 }, "Release (s)", NormalisableRange<float> (0.01f, 2.f, 0.f, 0.4f), 0.15f));
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "noise", 1 }, "Ruido de ar", NormalisableRange<float> (0.f, 1.f), 0.1f));
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "body", 1 }, "Ressonancia do corpo", NormalisableRange<float> (0.f, 1.f), 0.5f));
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "bright", 1 }, "Brilho", NormalisableRange<float> (0.f, 1.f), 0.6f));
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "gain", 1 }, "Volume (dB)", NormalisableRange<float> (-36.f, 12.f), 0.f));
    p.push_back (std::make_unique<AudioParameterBool>  (ParameterID { "limOn", 1 }, "Limiter", true));
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "ceiling", 1 }, "Teto do limiter (dB)", NormalisableRange<float> (-12.f, 0.f), -0.3f));
    return { p.begin(), p.end() };
}

bool ResonanzSanfonaProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    auto o = l.getMainOutputChannelSet();
    return o == juce::AudioChannelSet::stereo() || o == juce::AudioChannelSet::mono();
}

void ResonanzSanfonaProcessor::prepareToPlay (double sr, int)
{
    synth.setCurrentPlaybackSampleRate (sr);
    body.prepare (sr);
    limiter.prepare (sr, getTotalNumOutputChannels());
    setLatencySamples (limiter.getLatency());
    outGain.reset (sr, 0.05); bellowsSmooth.reset (sr, 0.02);
    outGain.setCurrentAndTargetValue (1.0f); bellowsSmooth.setCurrentAndTargetValue (1.0f);
}

void ResonanzSanfonaProcessor::resetAllVoices()
{
    for (int i = 0; i < synth.getNumVoices(); ++i)
        if (auto* v = dynamic_cast<SanfonaVoice*> (synth.getVoice (i))) v->resetState();
    body.reset(); limiter.reset();
}

void ResonanzSanfonaProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    for (const auto m : midi)
    {
        auto msg = m.getMessage();
        if (msg.isController())
        {
            if (msg.getControllerNumber() == 1)  cc1  = 0.3f + 0.7f * msg.getControllerValue() / 127.0f;
            if (msg.getControllerNumber() == 11) cc11 = msg.getControllerValue() / 127.0f;
        }
    }
    bellowsSmooth.setTargetValue (cc1 * cc11);

    params.registro   = (int) *apvts.getRawParameterValue ("registro");
    params.musette    = *apvts.getRawParameterValue ("musette");
    params.pressure   = *apvts.getRawParameterValue ("pressure");
    params.attack     = *apvts.getRawParameterValue ("attack");
    params.release    = *apvts.getRawParameterValue ("release");
    params.noise      = *apvts.getRawParameterValue ("noise");
    params.brightness = *apvts.getRawParameterValue ("bright");
    params.bellows    = bellowsSmooth.skip (buffer.getNumSamples());
    const float bodyAmt = *apvts.getRawParameterValue ("body");
    outGain.setTargetValue (juce::Decibels::decibelsToGain ((float) *apvts.getRawParameterValue ("gain")));

    synth.renderNextBlock (buffer, midi, 0, buffer.getNumSamples());

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        const float g = outGain.getNextValue();
        for (int c = 0; c < buffer.getNumChannels(); ++c)
            buffer.setSample (c, i, body.process (c, buffer.getSample (c, i), bodyAmt) * g);
    }

    // ===== Proteção de saída =====
    if (SafetyLimiter::sanitize (buffer)) resetAllVoices();
    limiter.process (buffer, *apvts.getRawParameterValue ("limOn") > 0.5f, *apvts.getRawParameterValue ("ceiling"));
    SafetyLimiter::sanitize (buffer); // garantia final: nenhum NaN/Inf/denormal sai do plugin
}

juce::AudioProcessorEditor* ResonanzSanfonaProcessor::createEditor() { return new ResonanzSanfonaEditor (*this); }

void ResonanzSanfonaProcessor::getStateInformation (juce::MemoryBlock& d)
{
    if (auto xml = apvts.copyState().createXml()) copyXmlToBinary (*xml, d);
}
void ResonanzSanfonaProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType())) apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new ResonanzSanfonaProcessor(); }
