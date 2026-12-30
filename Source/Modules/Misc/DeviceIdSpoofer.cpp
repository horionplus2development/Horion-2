#include "DeviceIdSpoofer.h"

DeviceIdSpoofer::DeviceIdSpoofer() : Module("DeviceIDSpoofer", "Joins every server with a new random device ID", Category::Misc) { worksOnLatest = true; }

bool DeviceIdSpoofer::containsUppercase(std::string_view text) {
    for (const char letter : text) {
        if (std::isupper(static_cast<unsigned char>(letter))) return true;
    }
    return false;
}

void DeviceIdSpoofer::randomize(char* text, size_t length) {
    std::random_device random;
    std::uniform_int_distribution<size_t> digit(0, LowerDigits.size() - 1);
    const std::string_view digits = containsUppercase({ text, length }) ? UpperDigits : LowerDigits;
    for (size_t index = 0; index < length; ++index) {
        if (std::isalnum(static_cast<unsigned char>(text[index]))) text[index] = digits[digit(random)];
    }
}
