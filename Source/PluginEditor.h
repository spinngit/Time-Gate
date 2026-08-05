#pragma once

#include "PluginProcessor.h"

class TimeGateAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit TimeGateAudioProcessorEditor (TimeGateAudioProcessor& processor);
    ~TimeGateAudioProcessorEditor() override = default;

    void paint (juce::Graphics& graphics) override;
    void resized() override;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TimeGateAudioProcessorEditor)
};
