#pragma once

#include <cctype>
#include <string>
#include <string_view>

class GameText {
public:
    static std::string plainName(std::string_view nameTag);
    static std::string itemTitle(std::string_view itemName);

private:
    static constexpr std::string_view FormattingSign = "\xC2\xA7";
};
