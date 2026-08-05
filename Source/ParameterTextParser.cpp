#include "ParameterTextParser.h"

#include <charconv>
#include <cmath>
#include <cctype>
#include <string>
#include <string_view>

namespace timeGate::parameterText
{
namespace
{
struct ParsedInput
{
    double value;
    std::string unit;
};

bool isAsciiDigit (char character) noexcept
{
    return character >= '0' && character <= '9';
}

bool isAsciiWhitespace (char character) noexcept
{
    return std::isspace (static_cast<unsigned char> (character)) != 0;
}

char toAsciiLower (char character) noexcept
{
    if (character >= 'A' && character <= 'Z')
        return static_cast<char> (character - 'A' + 'a');

    return character;
}

bool equalsIgnoreCase (std::string_view text, std::string_view expected) noexcept
{
    if (text.size() != expected.size())
        return false;

    for (std::size_t index = 0; index < text.size(); ++index)
    {
        if (toAsciiLower (text[index]) != toAsciiLower (expected[index]))
            return false;
    }

    return true;
}

std::optional<ParsedInput> parseInput (const juce::String& text)
{
    const auto trimmed = text.trim().toStdString();

    if (trimmed.empty())
        return std::nullopt;

    std::size_t position = 0;

    if (trimmed[position] == '+' || trimmed[position] == '-')
        ++position;

    const auto integerStart = position;

    while (position < trimmed.size() && isAsciiDigit (trimmed[position]))
        ++position;

    if (position == integerStart)
        return std::nullopt;

    if (position < trimmed.size() && trimmed[position] == '.')
    {
        ++position;
        const auto fractionalStart = position;

        while (position < trimmed.size() && isAsciiDigit (trimmed[position]))
            ++position;

        if (position == fractionalStart)
            return std::nullopt;
    }

    const auto numberEnd = position;

    while (position < trimmed.size() && isAsciiWhitespace (trimmed[position]))
        ++position;

    const auto unit = trimmed.substr (position);
    auto number = std::string_view { trimmed }.substr (0, numberEnd);

    if (! number.empty() && number.front() == '+')
        number.remove_prefix (1);

    double value = 0.0;
    const auto result = std::from_chars (number.data(),
                                         number.data() + number.size(),
                                         value,
                                         std::chars_format::fixed);

    if (result.ec != std::errc {} || result.ptr != number.data() + number.size()
        || ! std::isfinite (value))
        return std::nullopt;

    return ParsedInput { value, unit };
}
}

std::optional<double> parseThreshold (const juce::String& text)
{
    const auto parsed = parseInput (text);

    if (! parsed.has_value()
        || (! parsed->unit.empty() && ! equalsIgnoreCase (parsed->unit, "dB")))
        return std::nullopt;

    return parsed->value;
}

std::optional<double> parseTime (const juce::String& text)
{
    const auto parsed = parseInput (text);

    if (! parsed.has_value())
        return std::nullopt;

    if (parsed->unit.empty())
        return parsed->value < 5.0 ? parsed->value : parsed->value * 0.001;

    if (equalsIgnoreCase (parsed->unit, "ms"))
        return parsed->value * 0.001;

    if (equalsIgnoreCase (parsed->unit, "s"))
        return parsed->value;

    return std::nullopt;
}

std::optional<double> parseDryWet (const juce::String& text)
{
    if (text.containsChar ('.'))
        return std::nullopt;

    const auto parsed = parseInput (text);

    if (! parsed.has_value() || (! parsed->unit.empty() && parsed->unit != "%"))
        return std::nullopt;

    return parsed->value;
}
}
