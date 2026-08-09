cmake_minimum_required(VERSION 3.22)

project(TimeGate VERSION 0.1.0 LANGUAGES C CXX)

add_subdirectory(external/JUCE)

juce_add_plugin(TimeGate
    COMPANY_NAME "Spinnage Factory"
    BUNDLE_ID "net.spinnage.timegate"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE Spng
    PLUGIN_CODE Tgat
    FORMATS VST3
    PRODUCT_NAME "Time Gate"
    VST3_CATEGORIES Fx
    NEEDS_WEB_BROWSER FALSE
    NEEDS_CURL FALSE
)

target_sources(TimeGate
    PRIVATE
        Source/ParameterTextParser.cpp
        Source/ParameterTextParser.h
        Source/PluginEditor.cpp
        Source/PluginEditor.h
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
)

target_compile_features(TimeGate PUBLIC cxx_std_17)

target_compile_definitions(TimeGate
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(TimeGate
    PRIVATE
        juce::juce_audio_processors
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)
