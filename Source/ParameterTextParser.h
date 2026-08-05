#pragma once

#include <juce_core/juce_core.h>

#include <optional>

namespace timeGate::parameterText
{
std::optional<double> parseThreshold (const juce::String& text);
std::optional<double> parseTime (const juce::String& text);
std::optional<double> parseDryWet (const juce::String& text);
}
