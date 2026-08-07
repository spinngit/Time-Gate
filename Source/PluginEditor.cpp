#include "PluginEditor.h"
#include "ParameterTextParser.h"

#include <cmath>

namespace
{
constexpr bool isDebug = false;
constexpr auto referenceWidth = 960;
constexpr auto referenceHeight = 540;
constexpr auto developerPanelWidth = 540;
constexpr auto debugReferenceWidth = referenceWidth + developerPanelWidth;
constexpr auto minimumWidth = 640;
constexpr auto minimumHeight = 360;
constexpr auto maximumWidth = 1920;
constexpr auto maximumHeight = 1080;
constexpr auto debugMinimumWidth = 1000;
constexpr auto debugMaximumWidth = 3000;
constexpr auto textBoxWidth = 113;
constexpr auto textBoxHeight = 30;
constexpr auto foundationLineWidth = 1.0f;
constexpr auto comboBoxCornerRadius = 3.0f;
constexpr auto comboBoxTextLeftPadding = 10;
constexpr auto comboBoxArrowAreaWidth = 28;
constexpr auto comboBoxChevronLineWidth = 1.5f;
constexpr auto comboBoxFontHeight = 16.0f;
constexpr auto popupMenuBorderSize = 1;
constexpr auto editorTimerFrequencyHz = 60;
constexpr auto noteDurationUpdateIntervalMs = 500.0;
constexpr auto minimumOpenIndicatorDisplayMs = 100.0;
constexpr auto wholeNoteDurationItemId = 1;
constexpr auto halfNoteDurationItemId = 2;
constexpr auto quarterNoteDurationItemId = 3;
constexpr auto eighthNoteDurationItemId = 4;
constexpr auto twelfthNoteDurationItemId = 5;
constexpr auto sixteenthNoteDurationItemId = 6;
constexpr auto wholeNoteMillisecondsPerMinute = 240000.0;
constexpr auto halfNoteMillisecondsPerMinute = 120000.0;
constexpr auto quarterNoteMillisecondsPerMinute = 60000.0;
constexpr auto eighthNoteMillisecondsPerMinute = 30000.0;
constexpr auto twelfthNoteMillisecondsPerMinute = 20000.0;
constexpr auto sixteenthNoteMillisecondsPerMinute = 15000.0;

constexpr auto thresholdParameterId = "threshold";
constexpr auto openTimeParameterId = "openTime";
constexpr auto lockoutTimeParameterId = "lockoutTime";
constexpr auto dryWetParameterId = "dryWet";
constexpr auto triggerModeParameterId = "triggerMode";

double getNoteDurationMillisecondsPerMinute (int selectedItemId) noexcept
{
    switch (selectedItemId)
    {
        case wholeNoteDurationItemId:
            return wholeNoteMillisecondsPerMinute;
        case halfNoteDurationItemId:
            return halfNoteMillisecondsPerMinute;
        case quarterNoteDurationItemId:
            return quarterNoteMillisecondsPerMinute;
        case eighthNoteDurationItemId:
            return eighthNoteMillisecondsPerMinute;
        case twelfthNoteDurationItemId:
            return twelfthNoteMillisecondsPerMinute;
        case sixteenthNoteDurationItemId:
            return sixteenthNoteMillisecondsPerMinute;
        default:
            jassertfalse;
            return sixteenthNoteMillisecondsPerMinute;
    }
}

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

void TimeGateAudioProcessorEditor::TimeGateLookAndFeel::drawComboBox (
    juce::Graphics& graphics,
    int width,
    int height,
    bool isButtonDown,
    int,
    int,
    int,
    int,
    juce::ComboBox& comboBox)
{
    if (width <= 0 || height <= 0)
        return;

    const auto alphaMultiplier = comboBox.isEnabled() ? 1.0f : 0.5f;
    const auto usesAccentColour = comboBox.isEnabled()
        && (isButtonDown
            || comboBox.isPopupActive()
            || comboBox.hasKeyboardFocus (true));
    const auto isHovered = comboBox.isEnabled() && comboBox.isMouseOver (true);

    auto frameColour = Palette::borderAndSeparator;
    auto arrowColour = Palette::secondaryText;

    if (usesAccentColour)
    {
        frameColour = Palette::orangeAccent;
        arrowColour = Palette::orangeAccent;
    }
    else if (isHovered)
    {
        frameColour = Palette::orangeHover;
        arrowColour = Palette::orangeHover;
    }

    const auto bounds = juce::Rectangle<float> (
        0.0f,
        0.0f,
        static_cast<float> (width),
        static_cast<float> (height));

    graphics.setColour (
        Palette::valueAndComboBoxInterior.withMultipliedAlpha (alphaMultiplier));
    graphics.fillRoundedRectangle (bounds, comboBoxCornerRadius);

    graphics.setColour (frameColour.withMultipliedAlpha (alphaMultiplier));
    graphics.drawRoundedRectangle (bounds.reduced (foundationLineWidth * 0.5f),
                                   comboBoxCornerRadius,
                                   foundationLineWidth);

    const auto arrowArea = juce::Rectangle<float> (
        static_cast<float> (width - comboBoxArrowAreaWidth),
        0.0f,
        static_cast<float> (comboBoxArrowAreaWidth),
        static_cast<float> (height));
    const auto arrowCentre = arrowArea.getCentre();

    juce::Path arrow;
    arrow.startNewSubPath (arrowCentre.x - 4.0f, arrowCentre.y - 2.0f);
    arrow.lineTo (arrowCentre.x, arrowCentre.y + 2.0f);
    arrow.lineTo (arrowCentre.x + 4.0f, arrowCentre.y - 2.0f);

    graphics.setColour (arrowColour.withMultipliedAlpha (alphaMultiplier));
    graphics.strokePath (
        arrow,
        juce::PathStrokeType (comboBoxChevronLineWidth,
                              juce::PathStrokeType::curved,
                              juce::PathStrokeType::rounded));
}

juce::Font TimeGateAudioProcessorEditor::TimeGateLookAndFeel::getComboBoxFont (
    juce::ComboBox&)
{
    return withDefaultMetrics (juce::FontOptions { comboBoxFontHeight });
}

void TimeGateAudioProcessorEditor::TimeGateLookAndFeel::positionComboBoxText (
    juce::ComboBox& comboBox,
    juce::Label& label)
{
    label.setBounds (comboBox.getLocalBounds());
    label.setBorderSize (juce::BorderSize<int> {
        0, comboBoxTextLeftPadding, 0, comboBoxArrowAreaWidth });
    label.setFont (getComboBoxFont (comboBox));
    label.setJustificationType (juce::Justification::centredLeft);
    label.setRepaintsOnMouseActivity (true);
}

void TimeGateAudioProcessorEditor::TimeGateLookAndFeel::drawPopupMenuBackground (
    juce::Graphics& graphics,
    int width,
    int height)
{
    graphics.fillAll (Palette::valueAndComboBoxInterior);

    if (width <= 0 || height <= 0)
        return;

    const auto bounds = juce::Rectangle<float> (
        0.0f,
        0.0f,
        static_cast<float> (width),
        static_cast<float> (height));

    graphics.setColour (Palette::borderAndSeparator);
    graphics.drawRect (bounds.reduced (foundationLineWidth * 0.5f),
                       foundationLineWidth);
}

void TimeGateAudioProcessorEditor::TimeGateLookAndFeel::drawPopupMenuItem (
    juce::Graphics& graphics,
    const juce::Rectangle<int>& area,
    bool isSeparator,
    bool isActive,
    bool isHighlighted,
    bool isTicked,
    bool hasSubMenu,
    const juce::String& text,
    const juce::String& shortcutKeyText,
    const juce::Drawable* icon,
    const juce::Colour* textColour)
{
    if (isSeparator)
    {
        auto separatorBounds = area.reduced (5, 0);
        separatorBounds.removeFromTop (juce::roundToInt (
            static_cast<float> (separatorBounds.getHeight()) * 0.5f - 0.5f));

        graphics.setColour (Palette::borderAndSeparator);
        graphics.fillRect (separatorBounds.removeFromTop (1));
        return;
    }

    auto itemBounds = area.reduced (1);
    const auto usesHighlight = isHighlighted && isActive;
    const auto alphaMultiplier = isActive ? 1.0f : 0.5f;

    if (usesHighlight)
    {
        graphics.setColour (Palette::orangeHover);
        graphics.fillRect (itemBounds);
    }

    const auto normalTextColour = textColour == nullptr
        ? Palette::primaryText
        : *textColour;
    const auto itemTextColour = (usesHighlight
                                     ? Palette::valueAndComboBoxInterior
                                     : normalTextColour)
                                    .withMultipliedAlpha (alphaMultiplier);

    graphics.setColour (itemTextColour);
    itemBounds.reduce (juce::jmin (5, area.getWidth() / 20), 0);

    auto font = getPopupMenuFont();
    const auto maximumFontHeight = static_cast<float> (itemBounds.getHeight()) / 1.3f;

    if (font.getHeight() > maximumFontHeight)
        font.setHeight (maximumFontHeight);

    graphics.setFont (font);

    auto iconArea = itemBounds.removeFromLeft (
        juce::roundToInt (maximumFontHeight)).toFloat();

    if (icon != nullptr)
    {
        icon->drawWithin (graphics,
                          iconArea,
                          juce::RectanglePlacement::centred
                              | juce::RectanglePlacement::onlyReduceInSize,
                          1.0f);
        itemBounds.removeFromLeft (juce::roundToInt (maximumFontHeight * 0.5f));
    }
    else if (isTicked)
    {
        auto tick = getTickShape (1.0f);
        const auto tickColour = usesHighlight
            ? Palette::valueAndComboBoxInterior
            : Palette::orangeAccent;

        graphics.setColour (tickColour.withMultipliedAlpha (alphaMultiplier));
        graphics.fillPath (
            tick,
            tick.getTransformToScaleToFit (
                iconArea.reduced (iconArea.getWidth() / 5.0f, 0.0f),
                true));
        graphics.setColour (itemTextColour);
    }

    graphics.setColour (itemTextColour);

    if (hasSubMenu)
    {
        const auto arrowHeight = 0.6f * getPopupMenuFont().getAscent();
        const auto arrowX = static_cast<float> (
            itemBounds.removeFromRight (static_cast<int> (arrowHeight)).getX());
        const auto arrowCentreY = static_cast<float> (itemBounds.getCentreY());

        juce::Path arrow;
        arrow.startNewSubPath (arrowX, arrowCentreY - arrowHeight * 0.5f);
        arrow.lineTo (arrowX + arrowHeight * 0.6f, arrowCentreY);
        arrow.lineTo (arrowX, arrowCentreY + arrowHeight * 0.5f);
        graphics.strokePath (arrow, juce::PathStrokeType (2.0f));
    }

    itemBounds.removeFromRight (3);
    graphics.drawFittedText (text,
                             itemBounds,
                             juce::Justification::centredLeft,
                             1);

    if (shortcutKeyText.isNotEmpty())
    {
        auto shortcutFont = font;
        shortcutFont.setHeight (shortcutFont.getHeight() * 0.75f);
        shortcutFont.setHorizontalScale (0.95f);
        graphics.setFont (shortcutFont);
        graphics.drawText (shortcutKeyText,
                           itemBounds,
                           juce::Justification::centredRight,
                           true);
    }
}

juce::Font TimeGateAudioProcessorEditor::TimeGateLookAndFeel::getPopupMenuFont()
{
    return withDefaultMetrics (juce::FontOptions { comboBoxFontHeight });
}

int TimeGateAudioProcessorEditor::TimeGateLookAndFeel::getPopupMenuBorderSize()
{
    return popupMenuBorderSize;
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
    const auto noteDurationReferenceBounds = juce::Rectangle<float> (
        24.0f, 449.0f, 912.0f, 67.0f);

    graphics.fillAll (Palette::wholeBackground);

    graphics.setColour (Palette::panel);
    graphics.fillRect (mainPanelBounds);

    graphics.setColour (Palette::borderAndSeparator);
    graphics.drawLine (256.0f, 24.0f, 256.0f, 516.0f, foundationLineWidth);
    graphics.drawLine (560.0f, 24.0f, 560.0f, 516.0f, foundationLineWidth);

    graphics.setColour (Palette::wholeBackground);
    graphics.fillRect (noteDurationReferenceBounds);

    graphics.setColour (Palette::borderAndSeparator);
    graphics.drawRect (mainPanelBounds, foundationLineWidth);
}

void TimeGateAudioProcessorEditor::DeveloperPanel::paint (juce::Graphics& graphics)
{
    const auto bounds = getLocalBounds().toFloat();
    graphics.setColour (Palette::panel);
    graphics.fillRect (bounds);
    graphics.setColour (Palette::borderAndSeparator);
    graphics.drawRect (bounds, foundationLineWidth);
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

void TimeGateAudioProcessorEditor::OpenIndicatorComponent::setLit (bool shouldBeLit)
{
    if (lit == shouldBeLit)
        return;

    lit = shouldBeLit;
    repaint();
}

void TimeGateAudioProcessorEditor::OpenIndicatorComponent::paint (juce::Graphics& graphics)
{
    const auto bounds = getLocalBounds().toFloat();
    graphics.setColour (lit ? Palette::openOn : Palette::openOff);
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

    if constexpr (isDebug)
        contentComponent.setSize (debugReferenceWidth, referenceHeight);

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
    triggerModeComboBox.setColour (juce::ComboBox::textColourId,
                                   Palette::primaryText);
    contentComponent.addAndMakeVisible (triggerModeComboBox);

    noteDurationValueComboBox.addItem ("1", wholeNoteDurationItemId);
    noteDurationValueComboBox.addItem ("1/2", halfNoteDurationItemId);
    noteDurationValueComboBox.addItem ("1/4", quarterNoteDurationItemId);
    noteDurationValueComboBox.addItem ("1/8", eighthNoteDurationItemId);
    noteDurationValueComboBox.addItem ("1/12", twelfthNoteDurationItemId);
    noteDurationValueComboBox.addItem ("1/16", sixteenthNoteDurationItemId);
    noteDurationValueComboBox.setColour (juce::ComboBox::textColourId,
                                         Palette::primaryText);
    noteDurationValueComboBox.setSelectedId (sixteenthNoteDurationItemId,
                                             juce::dontSendNotification);
    noteDurationValueComboBox.onChange = [this]
    {
        updateNoteDurationReference();
        lastNoteDurationUpdateTimeMs = juce::Time::getMillisecondCounterHiRes();
    };

    configureLabel (thresholdLabel, "Threshold", Palette::secondaryText);
    configureLabel (openTimeLabel, "Open Time", Palette::secondaryText);
    configureLabel (lockoutTimeLabel, "Lockout Time", Palette::secondaryText);
    configureLabel (dryWetLabel, "Dry/Wet", Palette::secondaryText);
    configureLabel (triggerModeLabel, "Trigger Mode", Palette::secondaryText);
    configureLabel (noteDurationReferenceLabel,
                    "Note Duration Reference",
                    Palette::secondaryText);
    configureLabel (noteDurationTimingLabel,
                    "--.-- ms / ---.-- BPM",
                    Palette::primaryText);

    noteDurationReferenceLabel.setJustificationType (juce::Justification::centredLeft);
    noteDurationTimingLabel.setJustificationType (juce::Justification::centredLeft);

    contentComponent.addAndMakeVisible (thresholdLabel);
    contentComponent.addAndMakeVisible (openTimeLabel);
    contentComponent.addAndMakeVisible (lockoutTimeLabel);
    contentComponent.addAndMakeVisible (dryWetLabel);
    contentComponent.addAndMakeVisible (triggerModeLabel);
    contentComponent.addAndMakeVisible (noteDurationReferenceLabel);
    contentComponent.addAndMakeVisible (noteDurationValueComboBox);
    contentComponent.addAndMakeVisible (noteDurationTimingLabel);
    contentComponent.addAndMakeVisible (openIndicator);

    if constexpr (isDebug)
    {
        contentComponent.addAndMakeVisible (developerPanel);
        developerPanel.setBounds (referenceWidth,
                                  0,
                                  developerPanelWidth,
                                  referenceHeight);
    }

    thresholdSlider.setBounds (95, 202, 113, 138);
    thresholdLabel.setBounds (76, 349, 150, 24);
    openIndicator.setBounds (301, 99, 208, 208);
    triggerModeComboBox.setBounds (305, 353, 199, 36);
    triggerModeLabel.setBounds (305, 398, 199, 24);
    openTimeSlider.setBounds (604, 95, 113, 137);
    openTimeLabel.setBounds (594, 238, 134, 24);
    lockoutTimeSlider.setBounds (605, 272, 113, 136);
    lockoutTimeLabel.setBounds (583, 418, 156, 24);
    dryWetSlider.setBounds (783, 199, 113, 143);
    dryWetLabel.setBounds (773, 349, 130, 24);
    noteDurationReferenceLabel.setBounds (272, 468, 210, 28);
    noteDurationValueComboBox.setBounds (520, 464, 129, 36);
    noteDurationTimingLabel.setBounds (665, 468, 200, 28);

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

    if constexpr (isDebug)
    {
        setResizeLimits (debugMinimumWidth,
                         minimumHeight,
                         debugMaximumWidth,
                         maximumHeight);

        if (auto* boundsConstrainer = getConstrainer())
            boundsConstrainer->setFixedAspectRatio (
                static_cast<double> (debugReferenceWidth)
                / static_cast<double> (referenceHeight));

        setSize (debugReferenceWidth, referenceHeight);
    }
    else
    {
        setResizeLimits (minimumWidth, minimumHeight, maximumWidth, maximumHeight);

        if (auto* boundsConstrainer = getConstrainer())
            boundsConstrainer->setFixedAspectRatio (static_cast<double> (referenceWidth)
                                                   / static_cast<double> (referenceHeight));

        setSize (referenceWidth, referenceHeight);
    }

    const auto currentTimeMs = juce::Time::getMillisecondCounterHiRes();
    lastSeenOpenStartGeneration = processor.getOpenStartGenerationForUi();

    if (processor.isOpenForUi())
    {
        openIndicatorHoldUntilMs = currentTimeMs + minimumOpenIndicatorDisplayMs;
        openIndicator.setLit (true);
    }

    updateNoteDurationReference();
    lastNoteDurationUpdateTimeMs = currentTimeMs;
    startTimerHz (editorTimerFrequencyHz);
}

TimeGateAudioProcessorEditor::~TimeGateAudioProcessorEditor()
{
    stopTimer();
    noteDurationValueComboBox.hidePopup();
    triggerModeComboBox.hidePopup();
    contentComponent.setLookAndFeel (nullptr);
}

void TimeGateAudioProcessorEditor::timerCallback()
{
    const auto currentTimeMs = juce::Time::getMillisecondCounterHiRes();
    updateOpenIndicator (currentTimeMs);

    if (currentTimeMs - lastNoteDurationUpdateTimeMs >= noteDurationUpdateIntervalMs)
    {
        updateNoteDurationReference();
        lastNoteDurationUpdateTimeMs = currentTimeMs;
    }
}

void TimeGateAudioProcessorEditor::updateOpenIndicator (double currentTimeMs)
{
    const auto openStartGeneration = processor.getOpenStartGenerationForUi();

    if (openStartGeneration != lastSeenOpenStartGeneration)
    {
        lastSeenOpenStartGeneration = openStartGeneration;
        openIndicatorHoldUntilMs = currentTimeMs + minimumOpenIndicatorDisplayMs;
    }

    openIndicator.setLit (processor.isOpenForUi()
                          || currentTimeMs < openIndicatorHoldUntilMs);
}

void TimeGateAudioProcessorEditor::updateNoteDurationReference()
{
    const auto bpm = processor.getBpmForUi();
    auto timingText = juce::String { "--.-- ms / ---.-- BPM" };

    if (std::isfinite (bpm) && bpm > 0.0)
    {
        const auto millisecondsPerMinute = getNoteDurationMillisecondsPerMinute (
            noteDurationValueComboBox.getSelectedId());
        const auto milliseconds = millisecondsPerMinute / bpm;

        if (std::isfinite (milliseconds))
        {
            timingText = juce::String (milliseconds, 2)
                + " ms / " + juce::String (bpm, 2) + " BPM";
        }
    }

    if (noteDurationTimingLabel.getText() != timingText)
        noteDurationTimingLabel.setText (timingText, juce::dontSendNotification);
}

void TimeGateAudioProcessorEditor::paint (juce::Graphics& graphics)
{
    graphics.fillAll (Palette::wholeBackground);
}

void TimeGateAudioProcessorEditor::resized()
{
    if constexpr (isDebug)
    {
        const auto scale = static_cast<float> (getWidth())
            / static_cast<float> (debugReferenceWidth);
        contentComponent.setTransform (juce::AffineTransform::scale (scale));
    }
    else
    {
        const auto scale = static_cast<float> (getWidth())
            / static_cast<float> (referenceWidth);
        contentComponent.setTransform (juce::AffineTransform::scale (scale));
    }
}
