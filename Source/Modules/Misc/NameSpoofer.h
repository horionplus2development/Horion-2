#pragma once

#include <Modules/Module.h>

class NameSpoofer : public Module {
public:
    NameSpoofer();

    void onEnable() override;
    void onDisable() override;
    void onUpdate(LocalPlayer* player) override;

    static std::optional<std::string> spoof(std::string_view text);
    static std::optional<std::string> getFakeName();
    static std::string getRealName();
    static void learnProfileName(std::string_view name) { profileName.set(std::string(name)); }

private:
    static bool isSameLetter(char first, char second);
    static bool isSameName(std::string_view first, std::string_view second);
    static std::optional<std::string> replaceName(std::string_view text, const std::string& real, const std::string& fake);
    void updateFakeName();

    TextSetting* typedName;

    static inline std::atomic<bool> isActive = false;
    static inline Shared<std::string> fakeName;
    static inline Shared<std::string> username;
    static inline Shared<std::string> profileName;
};
