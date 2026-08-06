#include "PluginEditor.h"
#include "ParameterTextParser.h"

namespace
{
constexpr auto referenceWidth = 960;
constexpr auto referenceHeight = 540;
constexpr auto minimumWidth = 640;
constexpr auto minimumHeight = 360;
constexpr auto maximumWidth = 1920;
constexpr auto maximumHeight = 1080;
constexpr auto textBoxWidth = 113;
constexpr auto textBoxHeight = 30;
constexpr auto foundationLineWidth = 1.0f;

constexpr auto thresholdParameterId = "threshold";
constexpr auto openTimeParameterId = "openTime";
constexpr auto lockoutTimeParameterId = "lockoutTime";
constexpr auto dryWetParameterId = "dryWet";
constexpr auto triggerModeParameterId = "triggerMode";

void configureSlider (juce::Slider& slider,
                      juce::AudioProcessorValueTreeState& state,
                      const juce::String& parameterId,
                      bool isTextBoxEditable)
{
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setRotaryParameters (1.2f * juce::MathConstants<float>::pi,
                                2.8f * juce::MathConstants<float>::pi,
                                true);
    slider.setTextBoxStyle (juce::Slider::TextBoxAbove,
                            ! isTextBoxEditable,
                            textBoxWidth,
                            textBoxHeight);
    slider.setTextBoxIsEditable (isTextBoxEditable);

    if (const auto* parameter = state.getParameter (parameterId))
    {
        const auto& range = parameter->getNormalisableRange();
        slider.setRange (static_cast<double> (range.start),
                         static_cast<double> (range.end),
                         static_cast<double> (range.interval));
        slider.setSkewFactor (static_cast<double> (range.skew), range.symmetricSkew);
    }
    else
    {
        jassertfalse;
    }
}

void configureLabel (juce::Label& label,
                     const juce::String& text,
                     juce::Colour textColour)
{
    label.setText (text, juce::dontSendNotification);
    label.setFont (label.getFont().withHeight (15.0f));
    label.setColour (juce::Label::textColourId, textColour);
    label.setEditable (false, false, false);
    label.setJustificationType (juce::Justification::centred);
    label.setInterceptsMouseClicks (false, false);
    label.setWantsKeyboardFocus (false);
}
}

void TimeGateAudioProcessorEditor::TimeGateLookAndFeel::drawRotarySlider (
    juce::Graphics& graphics,
    int x,
    int y,
    int width,
    int height,
    float sliderPosProportional,
    float rotaryStartAngle,
    float rotaryEndAngle,
    juce::Slider& slider)
{
    const auto diameter = juce::jmin (100.0f,
                                      static_cast<float> (width),
                                      static_cast<float> (height));

    if (diameter <= 0.0f)
        return;

    const auto knobBounds = juce::Rectangle<float> (
        static_cast<float> (x) + (static_cast<float> (width) - diameter) * 0.5f,
        static_cast<float> (y) + static_cast<float> (height) - diameter,
        diameter,
        diameter);

    const auto centre = knobBounds.getCentre();
    const auto arcRadius = diameter * 0.44f;
    const auto arcLineWidth = diameter * 0.04f;
    const auto centreRadius = diameter * 0.31f;
    const auto pointerStartRadius = diameter * 0.08f;
    const auto pointerEndRadius = diameter * 0.27f;
    const auto pointerLineWidth = diameter * 0.02f;

    const auto sliderPosition = juce::jlimit (0.0f, 1.0f, sliderPosProportional);
    const auto currentAngle = rotaryStartAngle
        + sliderPosition * (rotaryEndAngle - rotaryStartAngle);
    const auto alphaMultiplier = slider.isEnabled() ? 1.0f : 0.5f;

    graphics.setColour (
        Palette::valueAndComboBoxInterior.withMultipliedAlpha (alphaMultiplier));
    graphics.fillEllipse (
        juce::Rectangle<float> (centreRadius * 2.0f, centreRadius * 2.0f)
            .withCentre (centre));

    const juce::PathStrokeType arcStroke (
        arcLineWidth,
        juce::PathStrokeType::curved,
        juce::PathStrokeType::rounded);

    juce::Path backgroundArc;
    backgroundArc.addCentredArc (centre.x,
                                 centre.y,
                                 arcRadius,
                                 arcRadius,
                                 0.0f,
                                 rotaryStartAngle,
                                 rotaryEndAngle,
                                 true);
    graphics.setColour (
        Palette::borderAndSeparator.withMultipliedAlpha (alphaMultiplier));
    graphics.strokePath (backgroundArc, arcStroke);

    if (sliderPosition > 0.0f)
    {
        juce::Path valueArc;
        valueArc.addCentredArc (centre.x,
                                centre.y,
                                arcRadius,
                                arcRadius,
                                0.0f,
                                rotaryStartAngle,
                                currentAngle,
                                true);
        graphics.setColour (
            Palette::orangeAccent.withMultipliedAlpha (alphaMultiplier));
        graphics.strokePath (valueArc, arcStroke);
    }

    juce::Path pointer;
    pointer.startNewSubPath (
        centre.getPointOnCircumference (pointerStartRadius, currentAngle));
    pointer.lineTo (
        centre.getPointOnCircumference (pointerEndRadius, currentAngle));

    graphics.setColour (
        Palette::primaryText.withMultipliedAlpha (alphaMultiplier));
    graphics.strokePath (
        pointer,
        juce::PathStrokeType (pointerLineWidth,
                              juce::PathStrokeType::curved,
                              juce::PathStrokeType::rounded));
}

juce::Label* TimeGateAudioProcessorEditor::TimeGateLookAndFeel::createSliderTextBox (
    juce::Slider& slider)
{
    auto* label = juce::LookAndFeel_V4::createSliderTextBox (slider);

    label->setFont (label->getFont().withHeight (15.0f));
    label->setJustificationType (juce::Justification::centred);
    label->setColour (juce::Label::textWhenEditingColourId,
                      Palette::primaryText);
    label->setColour (juce::Label::backgroundWhenEditingColourId,
                      Palette::valueAndComboBoxInterior);
    label->setColour (juce::Label::outlineWhenEditingColourId,
                      Palette::borderAndSeparator);
    label->setColour (juce::TextEditor::highlightedTextColourId,
                      Palette::primaryText);
    label->setColour (juce::CaretComponent::caretColourId,
                      Palette::orangeAccent);

    label->onEditorShow = [label]
    {
        if (auto* editor = label->getCurrentTextEditor())
            editor->setJustification (juce::Justification::centred);
    };

    return label;
}

void TimeGateAudioProcessorEditor::ContentComponent::paint (juce::Graphics& graphics)
{
    const auto mainPanelBounds = juce::Rectangle<float> (24.0f, 24.0f, 912.0f, 492.0f);

    graphics.fillAll (Palette::wholeBackground);

    graphics.setColour (Palette::panel);
    graphics.fillRect (mainPanelBounds);

    graphics.setColour (Palette::borderAndSeparator);
    graphics.drawRect (mainPanelBounds, foundationLineWidth);
    graphics.drawLine (256.0f, 24.0f, 256.0f, 516.0f, foundationLineWidth);
    graphics.drawLine (560.0f, 24.0f, 560.0f, 516.0f, foundationLineWidth);
}

TimeGateAudioProcessorEditor::SafeTextSlider::SafeTextSlider (ParameterType parameterTypeToUse)
    : parameterType (parameterTypeToUse)
{
}

double TimeGateAudioProcessorEditor::SafeTextSlider::getValueFromText (const juce::String& text)
{
    std::optional<double> parsedValue;

    switch (parameterType)
    {
        case ParameterType::threshold:
            parsedValue = timeGate::parameterText::parseThreshold (text);
            break;

        case ParameterType::time:
            parsedValue = timeGate::parameterText::parseTime (text);
            break;

        case ParameterType::dryWet:
            parsedValue = timeGate::parameterText::parseDryWet (text);
            break;
    }

    return parsedValue.value_or (getValue());
}

TimeGateAudioProcessorEditor::OpenIndicatorComponent::OpenIndicatorComponent()
{
    setInterceptsMouseClicks (false, false);
    setWantsKeyboardFocus (false);
}

void TimeGateAudioProcessorEditor::OpenIndicatorComponent::paint (juce::Graphics& graphics)
{
    const auto bounds = getLocalBounds().toFloat();
    graphics.setColour (Palette::openOff);
    graphics.fillRect (bounds);
    graphics.setColour (Palette::borderAndSeparator);
    graphics.drawRect (bounds, foundationLineWidth);
}

TimeGateAudioProcessorEditor::TimeGateAudioProcessorEditor (TimeGateAudioProcessor& processorToUse)
    : AudioProcessorEditor (&processorToUse),
      processor (processorToUse)
{
    auto& state = processor.getValueTreeState();

    addAndMakeVisible (contentComponent);
    contentComponent.setBounds (0, 0, referenceWidth, referenceHeight);
    contentComponent.setLookAndFeel (&timeGateLookAndFeel);

    configureSlider (thresholdSlider, state, thresholdParameterId, true);
    configureSlider (openTimeSlider, state, openTimeParameterId, true);
    configureSlider (lockoutTimeSlider, state, lockoutTimeParameterId, true);
    configureSlider (dryWetSlider, state, dryWetParameterId, true);

    contentComponent.addAndMakeVisible (thresholdSlider);
    contentComponent.addAndMakeVisible (openTimeSlider);
    contentComponent.addAndMakeVisible (lockoutTimeSlider);
    contentComponent.addAndMakeVisible (dryWetSlider);

    for (auto* slider : { &thresholdSlider,
                          &openTimeSlider,
                          &lockoutTimeSlider,
                          &dryWetSlider })
    {
        slider->setColour (juce::Slider::textBoxTextColourId,
                           Palette::primaryText);
        slider->setColour (juce::Slider::textBoxBackgroundColourId,
                           Palette::valueAndComboBoxInterior);
        slider->setColour (juce::Slider::textBoxOutlineColourId,
                           Palette::borderAndSeparator);
        slider->setColour (juce::Slider::textBoxHighlightColourId,
                           Palette::orangeAccent.withAlpha (0.40f));
    }

    triggerModeComboBox.addItem ("SHOT", 1);
    triggerModeComboBox.addItem ("RETRIG", 2);
    contentComponent.addAndMakeVisible (triggerModeComboBox);

    configureLabel (thresholdLabel, "Threshold", Palette::secondaryText);
    configureLabel (openTimeLabel, "Open Time", Palette::secondaryText);
    configureLabel (lockoutTimeLabel, "Lockout Time", Palette::secondaryText);
    configureLabel (dryWetLabel, "Dry/Wet", Palette::secondaryText);
    configureLabel (triggerModeLabel, "Trigger Mode", Palette::secondaryText);

    contentComponent.addAndMakeVisible (thresholdLabel);
    contentComponent.addAndMakeVisible (openTimeLabel);
    contentComponent.addAndMakeVisible (lockoutTimeLabel);
    contentComponent.addAndMakeVisible (dryWetLabel);
    contentComponent.addAndMakeVisible (triggerModeLabel);
    contentComponent.addAndMakeVisible (openIndicator);

    thresholdSlider.setBounds (95, 222, 113, 138);
    thresholdLabel.setBounds (76, 369, 150, 24);
    openIndicator.setBounds (301, 119, 208, 208);
    triggerModeComboBox.setBounds (305, 376, 199, 29);
    triggerModeLabel.setBounds (305, 418, 199, 24);
    openTimeSlider.setBounds (604, 115, 113, 137);
    openTimeLabel.setBounds (594, 258, 134, 24);
    lockoutTimeSlider.setBounds (605, 292, 113, 136);
    lockoutTimeLabel.setBounds (583, 438, 156, 24);
    dryWetSlider.setBounds (783, 219, 113, 143);
    dryWetLabel.setBounds (773, 369, 130, 24);

    thresholdAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        state, thresholdParameterId, thresholdSlider);
    openTimeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        state, openTimeParameterId, openTimeSlider);
    lockoutTimeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        state, lockoutTimeParameterId, lockoutTimeSlider);
    dryWetAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        state, dryWetParameterId, dryWetSlider);
    triggerModeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (
        state, triggerModeParameterId, triggerModeComboBox);

    setResizable (true, true);
    setResizeLimits (minimumWidth, minimumHeight, maximumWidth, maximumHeight);

    if (auto* boundsConstrainer = getConstrainer())
        boundsConstrainer->setFixedAspectRatio (static_cast<double> (referenceWidth)
                                               / static_cast<double> (referenceHeight));

    setSize (referenceWidth, referenceHeight);
}

TimeGateAudioProcessorEditor::~TimeGateAudioProcessorEditor()
{
    triggerModeComboBox.hidePopup();
    contentComponent.setLookAndFeel (nullptr);
}

void TimeGateAudioProcessorEditor::paint (juce::Graphics& graphics)
{
    graphics.fillAll (Palette::wholeBackground);
}

void TimeGateAudioProcessorEditor::resized()
{
    const auto scale = static_cast<float> (getWidth())
        / static_cast<float> (referenceWidth);
    contentComponent.setTransform (juce::AffineTransform::scale (scale));
}
