#pragma once

#include <Modules/Module.h>

class DeviceIdSpoofer : public Module {
public:
    DeviceIdSpoofer();

    static void randomize(char* text, size_t length);

private:
    static constexpr std::string_view LowerDigits = "0123456789abcdef";
    static constexpr std::string_view UpperDigits = "0123456789ABCDEF";

    static bool containsUppercase(std::string_view text);
};
