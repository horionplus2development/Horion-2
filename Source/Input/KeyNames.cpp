#include "KeyNames.h"

std::string KeyNames::nameOf(int key) {
    if ((key >= '0' && key <= '9') || (key >= 'A' && key <= 'Z')) return std::string(1, static_cast<char>(key));
    if (key >= VK_F1 && key <= VK_F24) return "F" + std::to_string(key - VK_F1 + 1);
    if (key >= VK_NUMPAD0 && key <= VK_NUMPAD9) return "Num" + std::to_string(key - VK_NUMPAD0);
    const auto* match = std::find_if(std::begin(NamedKeys), std::end(NamedKeys), [key](const NamedKey& named) { return named.key == key; });
    return match != std::end(NamedKeys) ? match->name : "Key" + std::to_string(key);
}

std::optional<char> KeyNames::letterOf(int key, bool holdsShift) {
    BYTE keyStates[KeyCount]{};
    if (holdsShift) keyStates[VK_SHIFT] = HeldKey;
    if (GetKeyState(VK_CAPITAL) & 1) keyStates[VK_CAPITAL] = ToggledKey;
    wchar_t typed[4]{};
    const UINT scanCode = MapVirtualKeyW(static_cast<UINT>(key), MAPVK_VK_TO_VSC);
    const int length = ToUnicode(static_cast<UINT>(key), scanCode, keyStates, typed, static_cast<int>(std::size(typed)), KeepKeyboardState);
    return length == 1 && typed[0] >= L' ' && typed[0] <= L'~' ? std::optional(static_cast<char>(typed[0])) : std::nullopt;
}

std::optional<int> KeyNames::fromName(const std::string& name) {
    for (int key = 0; key < KeyCount; ++key) {
        if (_stricmp(nameOf(key).c_str(), name.c_str()) == 0) return key;
    }
    return std::nullopt;
}
