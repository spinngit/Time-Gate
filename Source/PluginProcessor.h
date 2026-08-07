#pragma once

#include <atomic>
#include <cstdint>
#include <limits>

#include <juce_audio_processors/juce_audio_processors.h>

static_assert (std::atomic<std::uint64_t>::is_always_lock_free,
               "Time Gate requires lock-free 64-bit atomics on Windows x64.");

class TimeGateAudioProcessor final : public juce::AudioProcessor
{
public:
    TimeGateAudioProcessor();
    ~TimeGateAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getValueTreeState() noexcept { return parameters; }
    double getBpmForUi() const noexcept
    {
        return bpmForUi.load (std::memory_order_relaxed);
    }
    bool isOpenForUi() const noexcept
    {
        return openForUi.load (std::memory_order_relaxed);
    }
    std::uint64_t getOpenStartGenerationForUi() const noexcept
    {
        return openStartGenerationForUi.load (std::memory_order_relaxed);
    }

private:
    enum class GateState
    {
        armed,
        open,
        lockout
    };

    void resetDspState() noexcept;
    float updateDetectionEnvelope (float detectionInput) noexcept;
    bool detectThresholdTrigger (float triggerThreshold, float rearmThreshold) noexcept;
    std::uint64_t secondsToSamples (float seconds) const noexcept;
    void startOpenCycle (float openTimeSeconds, float lockoutTimeSeconds) noexcept;
    void updateGateEnvelope() noexcept;

    juce::AudioProcessorValueTreeState parameters;
    std::atomic<double> bpmForUi { std::numeric_limits<double>::quiet_NaN() };
    std::atomic<bool> openForUi { false };
    std::atomic<std::uint64_t> openStartGenerationForUi { 0 };
    std::atomic<float>* thresholdParameter { nullptr };
    std::atomic<float>* openTimeParameter { nullptr };
    std::atomic<float>* lockoutTimeParameter { nullptr };
    std::atomic<float>* dryWetParameter { nullptr };
    std::atomic<float>* triggerModeParameter { nullptr };
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> dryWetSmoothed { 1.0f };
    GateState gateState { GateState::armed };
    double currentSampleRate { 44100.0 };
    std::uint64_t remainingStateSamples { 0 };
    float attackCoefficient { 1.0f };
    float releaseCoefficient { 1.0f };
    float detectionEnvelope { 0.0f };
    float gateEnvelope { 0.0f };
    std::uint64_t fixedFadeSamples { 0 };
    std::uint64_t openCycleSamples { 0 };
    std::uint64_t openSampleIndex { 0 };
    std::uint64_t fadeInSamples { 0 };
    std::uint64_t fadeOutSamples { 0 };
    bool isTriggerArmed { true };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TimeGateAudioProcessor)
};
