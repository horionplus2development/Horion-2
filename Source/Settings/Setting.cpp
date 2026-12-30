#include "Setting.h"
#include "ColorSetting.h"
#include <sstream>

std::optional<float> Setting::parseNumber(std::string_view text) {
    float number = 0.0f;
    const auto result = std::from_chars(text.data(), text.data() + text.size(), number);
    return result.ec == std::errc() && std::isfinite(number) ? std::optional(number) : std::nullopt;
}

std::string ToggleSetting::serialize() const { return std::string(value ? On : Off); }

void ToggleSetting::deserialize(const std::string& text) {
    if (text == On || text == Off) value = text == On;
}

std::string SliderSetting::textFor(float amount) const {
    const int decimals = step >= 1.0f ? 0 : step >= 0.1f ? 1 : 2;
    return std::format("{:.{}f}", amount, decimals);
}

std::string SliderSetting::serialize() const { return std::format("{:.4f}", value.load()); }

void SliderSetting::deserialize(const std::string& text) {
    if (const std::optional<float> number = parseNumber(text)) set(*number);
}

std::string TextSetting::get() const {
    std::lock_guard lock(mutex);
    return text;
}

void TextSetting::type(char letter) {
    std::lock_guard lock(mutex);
    if (text.size() < LongestText) text += letter;
}

void TextSetting::eraseLast() {
    std::lock_guard lock(mutex);
    if (!text.empty()) text.pop_back();
}

void TextSetting::clear() {
    std::lock_guard lock(mutex);
    text.clear();
}

void TextSetting::deserialize(const std::string& saved) {
    std::lock_guard lock(mutex);
    text = saved.substr(0, LongestText);
}

void ModeSetting::cycle(int direction) {
    const int count = static_cast<int>(modes.size());
    selected = (selected + direction + count) % count;
}

void ModeSetting::deserialize(const std::string& text) {
    const auto match = std::find(modes.begin(), modes.end(), text);
    if (match != modes.end()) selected = static_cast<int>(match - modes.begin());
}

std::vector<std::string> ListSetting::getAll() const {
    std::lock_guard lock(mutex);
    return items;
}

bool ListSetting::add(const std::string& item) {
    std::lock_guard lock(mutex);
    if (std::find(items.begin(), items.end(), item) != items.end()) return false;
    items.push_back(item);
    ++version;
    return true;
}

bool ListSetting::remove(const std::string& item) {
    std::lock_guard lock(mutex);
    if (std::erase(items, item) == 0) return false;
    ++version;
    return true;
}

void ListSetting::clear() {
    std::lock_guard lock(mutex);
    items.clear();
    ++version;
}

std::string ListSetting::serialize() const {
    std::string text;
    for (const std::string& item : getAll()) text += (text.empty() ? "" : " ") + item;
    return text;
}

void ListSetting::deserialize(const std::string& text) {
    std::vector<std::string> saved;
    std::istringstream stream(text);
    for (std::string item; stream >> item;) saved.push_back(item);
    std::lock_guard lock(mutex);
    if (saved == items) return;
    items = std::move(saved);
    ++version;
}

Color Color::fromHue(float hue, float saturation, float brightness, float alpha) {
    const auto channel = [&](float offset) {
        const float position = std::fmod(offset + hue * 6.0f, 6.0f);
        const float amount = std::clamp(std::min(position, 4.0f - position), 0.0f, 1.0f);
        return brightness * (1.0f - saturation * amount);
    };
    return { channel(5.0f), channel(3.0f), channel(1.0f), alpha };
}

Color Color::mix(const Color& from, const Color& to, float amount) {
    const auto blend = [amount](float first, float second) { return first + (second - first) * amount; };
    return { blend(from.red, to.red), blend(from.green, to.green), blend(from.blue, to.blue), blend(from.alpha, to.alpha) };
}

std::string ColorSetting::serialize() const { return std::format("{:.4f} {:.4f} {:.4f} {:.4f}", hue.load(), saturation.load(), brightness.load(), alpha.load()); }

void ColorSetting::deserialize(const std::string& text) {
    const std::array<std::atomic<float>*, 4> parts = { &hue, &saturation, &brightness, &alpha };
    std::string_view remaining = text;
    for (std::atomic<float>* part : parts) {
        const size_t end = std::min(remaining.find(' '), remaining.size());
        if (const std::optional<float> number = parseNumber(remaining.substr(0, end))) *part = std::clamp(*number, 0.0f, 1.0f);
        remaining.remove_prefix(std::min(end + 1, remaining.size()));
    }
}
