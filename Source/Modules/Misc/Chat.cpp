#include "Chat.h"

Chat::Chat() : Module("Chat", "Sends your messages as \"> message | Horion+2\"", Category::Misc) {
    worksOnLatest = true;
    wide = add<ToggleSetting>("Wide", false);
}

std::string Chat::decorate(std::string_view message) const {
    const std::string decorated = "> " + std::string(message) + " | " + Client::Name;
    const std::string wideText = wide->value ? widen(decorated) : decorated;
    if (wideText.size() <= LongestMessage) return wideText;
    return decorated.size() <= LongestMessage ? decorated : std::string(message);
}

std::string Chat::widen(std::string_view text) {
    std::string wideText;
    for (size_t index = 0; index < text.size(); ++index) {
        const char letter = text[index];
        if (text.substr(index).starts_with(FormattingSign)) {
            wideText += text.substr(index, FormattingSign.size() + 1);
            index += FormattingSign.size();
        } else if (letter > ' ' && letter <= '~') {
            const int code = WideOffset + letter;
            wideText += { static_cast<char>(0xE0 | code >> 12), static_cast<char>(0x80 | (code >> 6 & 0x3F)), static_cast<char>(0x80 | (code & 0x3F)) };
        } else
            wideText += letter;
    }
    return wideText;
}
