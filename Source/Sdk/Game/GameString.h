#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <string>
#include <string_view>

class GameString {
public:
    explicit GameString(const std::string& borrowed) : heapText(borrowed.c_str()), size(borrowed.size()), capacity(std::max(borrowed.size(), sizeof(inlineText))) {}

    std::string_view view() const {
        if (size > LongestString) return {};
        const char* text = capacity >= sizeof(inlineText) ? heapText : inlineText;
        return text ? std::string_view(text, size) : std::string_view();
    }

    void forget() { size = 0; }

    void setShort(std::string_view text) {
        size = std::min(text.size(), LongestInline);
        capacity = LongestInline;
        std::fill(std::begin(inlineText), std::end(inlineText), '\0');
        std::copy_n(text.data(), size, inlineText);
    }

    static constexpr size_t LongestInline = 15;

private:
    static constexpr size_t LongestString = 4096;

    union {
        char inlineText[16];
        const char* heapText;
    };
    size_t size;
    size_t capacity;
};

static_assert(sizeof(GameString) == 0x20);
