#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
constexpr auto parameterStateType = "TimeGateParameters";
constexpr auto parameterVersionHint = 1;

juce::String formatThreshold (float value, int)
{
    return juce::String (value, 2) + " dB";
}

float parseThreshold (const juce::String& text)
{
    auto valueText = text.trim();

    if (valueText.endsWithIgnoreCase ("dB"))
        valueText = valueText.dropLastCharacters (2).trim();

    return juce::jlimit (-60.0f, 0.0f, valueText.getFloatValue());
}

juce::String formatTime (float value, int)
{
    if (value < 1.0f)
        return juce::String (value * 1000.0f, 2) + " ms";

    return juce::String (value, 2) + " s";
}

float parseTime (const juce::String& text)
{
    auto valueText = text.trim();
    auto scale = 1.0f;

    if (valueText.endsWithIgnoreCase ("ms"))
    {
        valueText = valueText.dropLastCharacters (2).trim();
        scale = 0.001f;
    }
    else if (valueText.endsWithIgnoreCase ("s"))
    {
        valueText = valueText.dropLastCharacters (1).trim();
    }

    return juce::jlimit (0.0f, 4.0f, valueText.getFloatValue() * scale);
}

juce::String formatDryWet (float value, int)
{
    return juce::String (value, 2) + " %";
}

float parseDryWet (const juce::String& text)
{
    auto valueText = text.trim();

    if (valueText.endsWithChar ('%'))
        valueText = valueText.dropLastCharacters (1).trim();

    return juce::jlimit (0.0f, 100.0f, valueText.getFloatValue());
}

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    auto thresholdRange = juce::NormalisableRange<float> { -60.0f, 0.0f, 0.01f };
    thresholdRange.setSkewForCentre (-10.0f);

    const auto thresholdAttributes = juce::AudioParameterFloatAttributes {}
        .withStringFromValueFunction (formatThreshold)
        .withValueFromStringFunction (parseThreshold);

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "threshold", parameterVersionHint },
        "Threshold",
        thresholdRange,
        -18.0f,
        thresholdAttributes));

    auto timeRange = juce::NormalisableRange<float> { 0.0f, 4.0f, 0.0001f };
    timeRange.setSkewForCentre (0.5f);

    const auto timeAttributes = juce::AudioParameterFloatAttributes {}
        .withStringFromValueFunction (formatTime)
        .withValueFromStringFunction (parseTime);

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "openTime", parameterVersionHint },
        "Open Time",
        timeRange,
        0.5f,
        timeAttributes));

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "lockoutTime", parameterVersionHint },
        "Lockout Time",
        timeRange,
        0.5f,
        timeAttributes));

    const auto dryWetAttributes = juce::AudioParameterFloatAttributes {}
        .withStringFromValueFunction (formatDryWet)
        .withValueFromStringFunction (parseDryWet);

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "dryWet", parameterVersionHint },
        "Dry/Wet",
        juce::NormalisableRange<float> { 0.0f, 100.0f, 0.01f },
        100.0f,
        dryWetAttributes));

    layout.add (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { "triggerMode", parameterVersionHint },
        "Trigger Mode",
        juce::StringArray { "SHOT", "RETRIG" },
        0));

    return layout;
}
}

TimeGateAudioProcessor::TimeGateAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, juce::Identifier { parameterStateType }, createParameterLayout())
{
}

void TimeGateAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused (sampleRate, samplesPerBlock);
}

void TimeGateAudioProcessor::releaseResources()
{
}

bool TimeGateAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& input = layouts.getMainInputChannelSet();
    const auto& output = layouts.getMainOutputChannelSet();

    if (input != output)
        return false;

    return output == juce::AudioChannelSet::mono()
        || output == juce::AudioChannelSet::stereo();
}

void TimeGateAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                           juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (buffer, midiMessages);
}

juce::AudioProcessorEditor* TimeGateAudioProcessor::createEditor()
{
    return new TimeGateAudioProcessorEditor (*this);
}

bool TimeGateAudioProcessor::hasEditor() const
{
    return true;
}

const juce::String TimeGateAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool TimeGateAudioProcessor::acceptsMidi() const
{
    return false;
}

bool TimeGateAudioProcessor::producesMidi() const
{
    return false;
}

bool TimeGateAudioProcessor::isMidiEffect() const
{
    return false;
}

double TimeGateAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int TimeGateAudioProcessor::getNumPrograms()
{
    return 1;
}

int TimeGateAudioProcessor::getCurrentProgram()
{
    return 0;
}

void TimeGateAudioProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused (index);
}

const juce::String TimeGateAudioProcessor::getProgramName (int index)
{
    juce::ignoreUnused (index);
    return {};
}

void TimeGateAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
    juce::ignoreUnused (index, newName);
}

void TimeGateAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    destData.reset();

    const auto state = parameters.copyState();

    if (const auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void TimeGateAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (data == nullptr || sizeInBytes <= 0)
        return;

    const auto xml = getXmlFromBinary (data, sizeInBytes);

    if (xml == nullptr)
        return;

    const auto expectedType = parameters.state.getType();

    if (xml->getTagName() != expectedType.toString())
        return;

    const auto state = juce::ValueTree::fromXml (*xml);

    if (state.isValid() && state.hasType (expectedType))
        parameters.replaceState (state);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TimeGateAudioProcessor();
}
