#include "PluginEditor.h"

TimeGateAudioProcessorEditor::TimeGateAudioProcessorEditor (TimeGateAudioProcessor& processor)
    : AudioProcessorEditor (&processor)
{
    // Temporary editor used only to verify that the VST3 can be opened by a host.
    setResizable (false, false);
    setSize (400, 200);
}

void TimeGateAudioProcessorEditor::paint (juce::Graphics& graphics)
{
    graphics.fillAll (juce::Colour::fromRGB (38, 38, 38));

    graphics.setColour (juce::Colours::white);
    graphics.setFont (28.0f);
    graphics.drawText ("Time Gate", 0, 62, getWidth(), 38, juce::Justification::centred);

    graphics.setColour (juce::Colours::lightgrey);
    graphics.setFont (15.0f);
    graphics.drawText ("VST3 shell 0.1.0", 0, 104, getWidth(), 24, juce::Justification::centred);
}

void TimeGateAudioProcessorEditor::resized()
{
}
