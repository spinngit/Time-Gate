#include "PluginProcessor.h"
#include "PluginEditor.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr auto parameterStateType = "TimeGateParameters";
constexpr auto parameterVersionHint = 1;
constexpr auto thresholdParameterId = "threshold";
constexpr auto openTimeParameterId = "openTime";
constexpr auto lockoutTimeParameterId = "lockoutTime";
constexpr auto dryWetParameterId = "dryWet";
constexpr auto triggerModeParameterId = "triggerMode";
constexpr auto attackTimeSeconds = 0.00010;
constexpr auto releaseTimeSeconds = 0.03000;
constexpr auto fixedFadeTimeSeconds = 0.00200f;
constexpr auto dryWetSmoothingTimeSeconds = 0.00500;
constexpr auto hysteresisDb = 3.0f;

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
    return juce::String (value, 0) + " %";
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
        juce::ParameterID { thresholdParameterId, parameterVersionHint },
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
        juce::ParameterID { openTimeParameterId, parameterVersionHint },
        "Open Time",
        timeRange,
        0.5f,
        timeAttributes));

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { lockoutTimeParameterId, parameterVersionHint },
        "Lockout Time",
        timeRange,
        0.5f,
        timeAttributes));

    const auto dryWetAttributes = juce::AudioParameterFloatAttributes {}
        .withStringFromValueFunction (formatDryWet)
        .withValueFromStringFunction (parseDryWet);

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { dryWetParameterId, parameterVersionHint },
        "Dry/Wet",
        juce::NormalisableRange<float> { 0.0f, 100.0f, 1.0f },
        100.0f,
        dryWetAttributes));

    layout.add (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { triggerModeParameterId, parameterVersionHint },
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
      parameters (*this, nullptr, juce::Identifier { parameterStateType }, createParameterLayout()),
      thresholdParameter (parameters.getRawParameterValue (thresholdParameterId)),
      openTimeParameter (parameters.getRawParameterValue (openTimeParameterId)),
      lockoutTimeParameter (parameters.getRawParameterValue (lockoutTimeParameterId)),
      dryWetParameter (parameters.getRawParameterValue (dryWetParameterId)),
      triggerModeParameter (parameters.getRawParameterValue (triggerModeParameterId))
{
    jassert (thresholdParameter != nullptr);
    jassert (openTimeParameter != nullptr);
    jassert (lockoutTimeParameter != nullptr);
    jassert (dryWetParameter != nullptr);
    jassert (triggerModeParameter != nullptr);
}

void TimeGateAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

    jassert (currentSampleRate > 0.0);

    if (currentSampleRate > 0.0)
    {
        attackCoefficient = static_cast<float> (
            std::exp (-1.0 / (attackTimeSeconds * currentSampleRate)));
        releaseCoefficient = static_cast<float> (
            std::exp (-1.0 / (releaseTimeSeconds * currentSampleRate)));
    }
    else
    {
        attackCoefficient = 1.0f;
        releaseCoefficient = 1.0f;
    }

    fixedFadeSamples = secondsToSamples (fixedFadeTimeSeconds);

    if (currentSampleRate > 0.0)
        dryWetSmoothed.reset (currentSampleRate, dryWetSmoothingTimeSeconds);
    else
        dryWetSmoothed.reset (0);

    const auto dryWetPercent = dryWetParameter != nullptr ? dryWetParameter->load() : 100.0f;
    const auto dryWetNormalised = juce::jlimit (0.0f, 1.0f, dryWetPercent * 0.01f);
    dryWetSmoothed.setCurrentAndTargetValue (dryWetNormalised);

    resetDspState();

    juce::ignoreUnused (samplesPerBlock);
}

void TimeGateAudioProcessor::releaseResources()
{
    resetDspState();
}

void TimeGateAudioProcessor::resetDspState() noexcept
{
    gateState = GateState::armed;
    openForUi.store (false, std::memory_order_relaxed);
    remainingStateSamples = 0;
    detectionEnvelope = 0.0f;
    gateEnvelope = 0.0f;
    openCycleSamples = 0;
    openSampleIndex = 0;
    fadeInSamples = 0;
    fadeOutSamples = 0;
    isTriggerArmed = true;
}

float TimeGateAudioProcessor::updateDetectionEnvelope (float detectionInput) noexcept
{
    const auto coefficient = detectionInput > detectionEnvelope
        ? attackCoefficient
        : releaseCoefficient;

    detectionEnvelope = coefficient * detectionEnvelope
        + (1.0f - coefficient) * detectionInput;

    return detectionEnvelope;
}

bool TimeGateAudioProcessor::detectThresholdTrigger (float triggerThreshold,
                                                     float rearmThreshold) noexcept
{
    if (! isTriggerArmed && detectionEnvelope <= rearmThreshold)
        isTriggerArmed = true;

    if (isTriggerArmed && detectionEnvelope >= triggerThreshold)
    {
        isTriggerArmed = false;
        return true;
    }

    return false;
}

std::uint64_t TimeGateAudioProcessor::secondsToSamples (float seconds) const noexcept
{
    if (! std::isfinite (seconds) || seconds <= 0.0f
        || ! std::isfinite (currentSampleRate) || currentSampleRate <= 0.0)
        return 0;

    const auto roundedSamples = std::llround (static_cast<double> (seconds) * currentSampleRate);
    return roundedSamples > 0 ? static_cast<std::uint64_t> (roundedSamples) : 0;
}

void TimeGateAudioProcessor::startOpenCycle (float openTimeSeconds,
                                             float lockoutTimeSeconds) noexcept
{
    const auto openSamples = secondsToSamples (openTimeSeconds);

    if (openSamples > 0)
    {
        gateState = GateState::open;
        openForUi.store (true, std::memory_order_relaxed);
        openStartGenerationForUi.fetch_add (1, std::memory_order_relaxed);
        remainingStateSamples = openSamples;
        openCycleSamples = openSamples;
        openSampleIndex = 0;

        if (fixedFadeSamples <= openSamples / 2)
        {
            fadeInSamples = fixedFadeSamples;
            fadeOutSamples = fixedFadeSamples;
        }
        else
        {
            fadeInSamples = openSamples / 2 + openSamples % 2;
            fadeOutSamples = openSamples - fadeInSamples;
        }

        return;
    }

    openCycleSamples = 0;
    openSampleIndex = 0;
    fadeInSamples = 0;
    fadeOutSamples = 0;
    gateEnvelope = 0.0f;
    gateState = GateState::lockout;
    openForUi.store (false, std::memory_order_relaxed);
    remainingStateSamples = secondsToSamples (lockoutTimeSeconds);
}

void TimeGateAudioProcessor::updateGateEnvelope() noexcept
{
    if (gateState != GateState::open || openCycleSamples == 0
        || openSampleIndex >= openCycleSamples)
    {
        gateEnvelope = 0.0f;
        return;
    }

    if (fadeInSamples > 0 && openSampleIndex < fadeInSamples)
    {
        if (fadeInSamples == 1)
        {
            gateEnvelope = 1.0f;
            return;
        }

        gateEnvelope = static_cast<float> (
            static_cast<double> (openSampleIndex)
            / static_cast<double> (fadeInSamples - 1));
        return;
    }

    const auto fadeOutStartIndex = openCycleSamples - fadeOutSamples;

    if (fadeOutSamples > 0 && openSampleIndex >= fadeOutStartIndex)
    {
        if (fadeOutSamples == 1)
        {
            gateEnvelope = 0.0f;
            return;
        }

        const auto fadeOutIndex = openSampleIndex - fadeOutStartIndex;
        gateEnvelope = static_cast<float> (
            1.0 - static_cast<double> (fadeOutIndex)
                / static_cast<double> (fadeOutSamples - 1));
        return;
    }

    gateEnvelope = 1.0f;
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
    juce::ignoreUnused (midiMessages);

    auto latestBpmForUi = std::numeric_limits<double>::quiet_NaN();

    if (const auto* audioPlayHead = getPlayHead())
    {
        if (const auto position = audioPlayHead->getPosition())
        {
            if (const auto bpm = position->getBpm())
            {
                if (std::isfinite (*bpm) && *bpm > 0.0)
                    latestBpmForUi = *bpm;
            }
        }
    }

    bpmForUi.store (latestBpmForUi, std::memory_order_relaxed);

    if (thresholdParameter == nullptr || openTimeParameter == nullptr
        || lockoutTimeParameter == nullptr || dryWetParameter == nullptr
        || triggerModeParameter == nullptr)
        return;

    const auto numChannels = buffer.getNumChannels();

    if (numChannels != 1 && numChannels != 2)
        return;

    auto* channel0 = buffer.getWritePointer (0);
    auto* channel1 = numChannels == 2 ? buffer.getWritePointer (1) : nullptr;

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        const auto thresholdDb = thresholdParameter->load();
        const auto openTimeSeconds = openTimeParameter->load();
        const auto lockoutTimeSeconds = lockoutTimeParameter->load();
        const auto dryWetPercent = dryWetParameter->load();
        const auto triggerMode = triggerModeParameter->load();
        const auto targetMix = juce::jlimit (0.0f, 1.0f, dryWetPercent * 0.01f);
        const auto triggerThreshold = juce::Decibels::decibelsToGain (thresholdDb);
        const auto rearmThreshold = juce::Decibels::decibelsToGain (thresholdDb - hysteresisDb);

        const auto dryChannel0 = channel0[sample];
        const auto dryChannel1 = channel1 != nullptr ? channel1[sample] : 0.0f;
        auto detectionInput = std::abs (dryChannel0);

        if (channel1 != nullptr)
            detectionInput = std::max (detectionInput, std::abs (dryChannel1));

        updateDetectionEnvelope (detectionInput);

        const auto triggerEvent = detectThresholdTrigger (triggerThreshold, rearmThreshold);
        auto openCycleStarted = false;

        if (gateState == GateState::lockout && remainingStateSamples == 0)
        {
            const auto isRetriggerMode = triggerMode == 1.0f;

            if (isRetriggerMode && detectionEnvelope >= triggerThreshold)
            {
                startOpenCycle (openTimeSeconds, lockoutTimeSeconds);
                openCycleStarted = true;
            }
            else
            {
                gateState = GateState::armed;
            }
        }

        if (! openCycleStarted && gateState == GateState::armed && triggerEvent)
        {
            startOpenCycle (openTimeSeconds, lockoutTimeSeconds);
            openCycleStarted = true;
        }

        const auto stateForCurrentSample = gateState;
        updateGateEnvelope();

        if (targetMix != dryWetSmoothed.getTargetValue())
            dryWetSmoothed.setTargetValue (targetMix);

        const auto mix = dryWetSmoothed.getNextValue();
        const auto wetChannel0 = dryChannel0 * gateEnvelope;

        if (mix == 0.0f)
            channel0[sample] = dryChannel0;
        else if (mix == 1.0f)
            channel0[sample] = wetChannel0;
        else
            channel0[sample] = dryChannel0 * (1.0f - mix) + wetChannel0 * mix;

        if (channel1 != nullptr)
        {
            const auto wetChannel1 = dryChannel1 * gateEnvelope;

            if (mix == 0.0f)
                channel1[sample] = dryChannel1;
            else if (mix == 1.0f)
                channel1[sample] = wetChannel1;
            else
                channel1[sample] = dryChannel1 * (1.0f - mix) + wetChannel1 * mix;
        }

        if (stateForCurrentSample == GateState::open && remainingStateSamples > 0)
        {
            if (openSampleIndex < openCycleSamples)
                ++openSampleIndex;

            --remainingStateSamples;

            if (remainingStateSamples == 0)
            {
                gateState = GateState::lockout;
                openForUi.store (false, std::memory_order_relaxed);
                remainingStateSamples = secondsToSamples (lockoutTimeSeconds);
                openCycleSamples = 0;
                openSampleIndex = 0;
                fadeInSamples = 0;
                fadeOutSamples = 0;
                gateEnvelope = 0.0f;
            }
        }
        else if (stateForCurrentSample == GateState::lockout && remainingStateSamples > 0)
        {
            --remainingStateSamples;
        }
    }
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
