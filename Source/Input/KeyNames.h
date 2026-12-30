#pragma once

#include <windows.h>
#include <algorithm>
#include <cstring>
#include <iterator>
#include <optional>
#include <string>

class KeyNames {
public:
    static constexpr int KeyCount = 256;

    static std::string nameOf(int key);
    static std::optional<char> letterOf(int key, bool holdsShift);
    static std::optional<int> fromName(const std::string& name);

private:
    static constexpr BYTE HeldKey = 0x80;
    static constexpr BYTE ToggledKey = 0x01;
    static constexpr UINT KeepKeyboardState = 4;

    struct NamedKey {
        int key;
        const char* name;
    };

    static constexpr NamedKey NamedKeys[] = { { 0, "None" }, { VK_INSERT, "Insert" }, { VK_DELETE, "Delete" }, { VK_HOME, "Home" }, { VK_END, "End" },
        { VK_PRIOR, "PageUp" }, { VK_NEXT, "PageDown" }, { VK_SHIFT, "Shift" }, { VK_CONTROL, "Ctrl" }, { VK_MENU, "Alt" }, { VK_LSHIFT, "LShift" },
        { VK_RSHIFT, "RShift" }, { VK_LCONTROL, "LCtrl" }, { VK_RCONTROL, "RCtrl" }, { VK_TAB, "Tab" }, { VK_SPACE, "Space" }, { VK_RETURN, "Enter" },
        { VK_BACK, "Backspace" }, { VK_CAPITAL, "CapsLock" }, { VK_LEFT, "Left" }, { VK_RIGHT, "Right" }, { VK_UP, "Up" }, { VK_DOWN, "Down" }, { VK_OEM_PERIOD, "." },
        { VK_OEM_COMMA, "," }, { VK_OEM_MINUS, "-" }, { VK_OEM_PLUS, "=" }, { VK_OEM_1, ";" }, { VK_OEM_2, "/" }, { VK_OEM_3, "`" }, { VK_OEM_4, "[" },
        { VK_OEM_5, "\\" }, { VK_OEM_6, "]" }, { VK_OEM_7, "'" } };
};
