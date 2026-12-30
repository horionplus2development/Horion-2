#include "NameSpoofer.h"

NameSpoofer::NameSpoofer() : Module("NameSpoofer", "Changes your username everywhere on your screen", Category::Misc) {
    worksOnLatest = true;
    typedName = add<TextSetting>("Name", "Player");
}

void NameSpoofer::onEnable() { updateFakeName(); }
void NameSpoofer::onDisable() { isActive = false; }

void NameSpoofer::onUpdate(LocalPlayer* player) {
    username.set(std::string(player->getUsername()));
    updateFakeName();
}

void NameSpoofer::updateFakeName() {
    const std::string typed = typedName->get();
    fakeName.set(typed);
    isActive = !typed.empty();
    setStatus(typed);
}

std::optional<std::string> NameSpoofer::getFakeName() { return isActive ? std::optional(fakeName.get()) : std::nullopt; }

std::string NameSpoofer::getRealName() {
    const std::string profile = profileName.get();
    return profile.empty() ? username.get() : profile;
}

bool NameSpoofer::isSameLetter(char first, char second) { return std::tolower(static_cast<unsigned char>(first)) == std::tolower(static_cast<unsigned char>(second)); }
bool NameSpoofer::isSameName(std::string_view first, std::string_view second) {
    return std::equal(first.begin(), first.end(), second.begin(), second.end(), isSameLetter);
}

std::optional<std::string> NameSpoofer::replaceName(std::string_view text, const std::string& real, const std::string& fake) {
    if (real.empty()) return std::nullopt;
    auto found = std::search(text.begin(), text.end(), real.begin(), real.end(), isSameLetter);
    if (found == text.end()) return std::nullopt;
    std::string replaced;
    auto copied = text.begin();
    while (found != text.end()) {
        replaced.append(copied, found);
        replaced += fake;
        copied = found + static_cast<std::ptrdiff_t>(real.size());
        found = std::search(copied, text.end(), real.begin(), real.end(), isSameLetter);
    }
    replaced.append(copied, text.end());
    return replaced;
}

std::optional<std::string> NameSpoofer::spoof(std::string_view text) {
    if (!isActive || text.empty()) return std::nullopt;
    const std::string fake = fakeName.get();
    const std::string user = username.get();
    const std::string profile = profileName.get();
    std::optional<std::string> spoofed = replaceName(text, user, fake);
    if (spoofed || isSameName(user, profile)) return spoofed;
    return replaceName(text, profile, fake);
}
