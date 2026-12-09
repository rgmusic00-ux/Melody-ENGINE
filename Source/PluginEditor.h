#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class DeltaMelodyEngineAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit DeltaMelodyEngineAudioProcessorEditor(DeltaMelodyEngineAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    DeltaMelodyEngineAudioProcessor& processor;
    juce::ComboBox genre, key, scale;
    juce::Slider bpm, complexity;
    juce::TextButton generate { "GENERATE" };
    juce::Label title, subtitle, status;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeltaMelodyEngineAudioProcessorEditor)
};
