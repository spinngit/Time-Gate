#pragma once

#include "PluginProcessor.h"

#include <memory>

class TimeGateAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit TimeGateAudioProcessorEditor (TimeGateAudioProcessor& processor);
    ~TimeGateAudioProcessorEditor() override;

    void paint (juce::Graphics& graphics) override;
    void resized() override;

private:
    class TimeGateLookAndFeel final : public juce::LookAndFeel_V4
    {
    };

    class SafeTextSlider final : public juce::Slider
    {
    public:
        enum class ParameterType
        {
            threshold,
            time,
            dryWet
        };

        explicit SafeTextSlider (ParameterType parameterTypeToUse);
        double getValueFromText (const juce::String& text) override;

    private:
        ParameterType parameterType;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SafeTextSlider)
    };

    class OpenIndicatorComponent final : public juce::Component
    {
    public:
        OpenIndicatorComponent();
        void paint (juce::Graphics& graphics) override;

    private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OpenIndicatorComponent)
    };

    TimeGateAudioProcessor& processor;
    TimeGateLookAndFeel timeGateLookAndFeel;
    juce::Component contentComponent;

    SafeTextSlider thresholdSlider { SafeTextSlider::ParameterType::threshold };
    SafeTextSlider openTimeSlider { SafeTextSlider::ParameterType::time };
    SafeTextSlider lockoutTimeSlider { SafeTextSlider::ParameterType::time };
    SafeTextSlider dryWetSlider { SafeTextSlider::ParameterType::dryWet };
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
