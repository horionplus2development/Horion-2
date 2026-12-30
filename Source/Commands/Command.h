#pragma once

#include <Memory/GameVersion.h>
#include <charconv>
#include <cmath>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

class Command {
public:
    using Arguments = std::vector<std::string>;

    Command(std::vector<std::string> names, std::string parameters, std::string description)
        : names(std::move(names)), parameters(std::move(parameters)), description(std::move(description)) {}
    virtual ~Command() = default;
    Command(const Command&) = delete;
    Command& operator=(const Command&) = delete;

    virtual void execute(const Arguments& arguments) = 0;

    const std::vector<std::string>& getNames() const { return names; }
    const std::string& getDescription() const { return description; }
    std::string getUsage() const;
    bool isSupported() const { return worksOnLatest || !GameVersion::isLatest(); }

protected:
    static std::string join(const Arguments& words, size_t first = 0, std::string_view separator = " ");
    static std::optional<float> parseNumber(std::string_view text);

    bool worksOnLatest = true;

private:
    const std::vector<std::string> names;
    const std::string parameters;
    const std::string description;
};
