#include "Command.h"
#include "CommandManager.h"

std::string Command::getUsage() const {
    std::string usage;
    for (const std::string& name : names) usage += (usage.empty() ? "" : "/") + std::string(1, CommandManager::Prefix) + name;
    return parameters.empty() ? usage : usage + " " + parameters;
}

std::string Command::join(const Arguments& words, size_t first, std::string_view separator) {
    std::string joined;
    for (size_t index = first; index < words.size(); ++index) {
        if (index > first) joined += separator;
        joined += words[index];
    }
    return joined;
}

std::optional<float> Command::parseNumber(std::string_view text) {
    if (text.starts_with('+')) text.remove_prefix(1);
    float number = 0.0f;
    const char* end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, number);
    const bool isNumber = result.ec == std::errc() && result.ptr == end && std::isfinite(number);
    return isNumber ? std::optional(number) : std::nullopt;
}
