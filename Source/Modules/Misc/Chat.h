#pragma once

#include <Modules/Module.h>

class Chat : public Module {
public:
    Chat();

    std::string decorate(std::string_view message) const;

private:
    static constexpr std::string_view FormattingSign = "\xC2\xA7";
    static constexpr size_t LongestMessage = 512;
    static constexpr int WideOffset = 0xFEE0;

    static std::string widen(std::string_view text);

    ToggleSetting* wide;
};
