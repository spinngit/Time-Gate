#include "PluginProcessor.h"
#include "PluginEditor.h"

TimeGateAudioProcessor::TimeGateAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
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
}

void TimeGateAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    juce::ignoreUnused (data, sizeInBytes);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TimeGateAudioProcessor();
}
