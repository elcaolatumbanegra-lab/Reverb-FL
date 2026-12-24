#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "ReverbEngine.h"

class ReverbProcessor : public juce::AudioProcessor {
public:
    ReverbProcessor();
    void prepareToPlay (double, int) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using juce::AudioProcessor::processBlock;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Reverb FL"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 20.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::StringArray presetNames() const;
    void loadPreset (const juce::String&);
    bool savePreset (const juce::String&);
    juce::String currentPreset() const { return apvts.state.getProperty ("preset", "Hall Bright"); }
    static juce::File presetFolder();
    juce::AudioProcessorValueTreeState apvts;
private:
    ReverbParams read() const;
    ReverbEngine engine;
};
