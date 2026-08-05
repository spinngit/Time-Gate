#pragma once

#include "PluginProcessor.h"

#include <memory>

class TimeGateAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit TimeGateAudioProcessorEditor (TimeGateAudioProcessor& processor);
    ~TimeGateAudioProcessorEditor() override = default;

    void paint (juce::Graphics& graphics) override;
    void resized() override;

private:
    class OpenIndicatorComponent final : public juce::Component
    {
    public:
        OpenIndicatorComponent();
        void paint (juce::Graphics& graphics) override;

    private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OpenIndicatorComponent)
    };

    TimeGateAudioProcessor& processor;
    juce::Component contentComponent;

    juce::Slider thresholdSlider;
    juce::Slider openTimeSlider;
    juce::Slider lockoutTimeSlider;
    juce::Slider dryWetSlider;
    juce::ComboBox triggerModeComboBox;

    juce::Label thresholdLabel;
    juce::Label openTimeLabel;
    juce::Label lockoutTimeLabel;
    juce::Label dryWetLabel;
    juce::Label triggerModeLabel;
    OpenIndicatorComponent openIndicator;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> thresholdAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> openTimeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> lockoutTimeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> dryWetAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> triggerModeAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TimeGateAudioProcessorEditor)
};
