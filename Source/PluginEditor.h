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
    struct Palette final
    {
        [[maybe_unused]] inline static const juce::Colour wholeBackground { 0xFF242628 };
        [[maybe_unused]] inline static const juce::Colour panel { 0xFF2E3134 };
        [[maybe_unused]] inline static const juce::Colour valueAndComboBoxInterior { 0xFF17191B };
        [[maybe_unused]] inline static const juce::Colour borderAndSeparator { 0xFF565B61 };
        [[maybe_unused]] inline static const juce::Colour primaryText { 0xFFECEDEF };
        [[maybe_unused]] inline static const juce::Colour secondaryText { 0xFFA6ABB1 };
        [[maybe_unused]] inline static const juce::Colour orangeAccent { 0xFFF29A2E };
        [[maybe_unused]] inline static const juce::Colour orangeHover { 0xFFFFAE42 };
        [[maybe_unused]] inline static const juce::Colour& openOff { wholeBackground };
        [[maybe_unused]] inline static const juce::Colour openOn { 0xFFFFAD56 };
    };

    class TimeGateLookAndFeel final : public juce::LookAndFeel_V4
    {
    public:
        void drawRotarySlider (juce::Graphics& graphics,
                               int x,
                               int y,
                               int width,
                               int height,
                               float sliderPosProportional,
                               float rotaryStartAngle,
                               float rotaryEndAngle,
                               juce::Slider& slider) override;

        juce::Label* createSliderTextBox (juce::Slider& slider) override;
    };

    class ContentComponent final : public juce::Component
    {
    public:
        ContentComponent() = default;

        void paint (juce::Graphics& graphics) override;

    private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ContentComponent)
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
    ContentComponent contentComponent;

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
