#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <charconv>
#include <cmath>
#include <format>
#include <functional>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

class Setting {
public:
    explicit Setting(std::string name) : name(std::move(name)) {}
    virtual ~Setting() = default;

    const std::string& getName() const { return name; }
    bool isVisible() const { return !condition || condition(); }
    void showWhen(std::function<bool()> visible) { condition = std::move(visible); }

    virtual std::string serialize() const = 0;
    virtual void deserialize(const std::string& text) = 0;

protected:
    static constexpr std::string_view On = "on";
    static constexpr std::string_view Off = "off";

    static std::optional<float> parseNumber(std::string_view text);

private:
    std::string name;
    std::function<bool()> condition;
};

class ToggleSetting : public Setting {
public:
    ToggleSetting(std::string name, bool value) : Setting(std::move(name)), value(value) {}
    void toggle() { value = !value; }
    std::string serialize() const override;
    void deserialize(const std::string& text) override;

    std::atomic<bool> value;
};

class SliderSetting : public Setting {
public:
    SliderSetting(std::string name, float value, float minimum, float maximum, float step)
        : Setting(std::move(name)), value(value), minimum(minimum), maximum(maximum), step(step), initial(value) {}
    void reset() { value = initial; }
    float fraction() const { return (value - minimum) / (maximum - minimum); }
    void setFraction(float amount) { set(minimum + (maximum - minimum) * amount); }
    void set(float wanted) { value = std::clamp(minimum + std::round((wanted - minimum) / step) * step, minimum, maximum); }

    std::string textFor(float amount) const;
    std::string valueText() const { return textFor(value); }
    std::string serialize() const override;
    void deserialize(const std::string& text) override;

    std::atomic<float> value;
    const float minimum;
    const float maximum;
    const float step;
    const float initial;
};

class ButtonSetting : public Setting {
public:
    ButtonSetting(std::string name, std::function<void()> action) : Setting(std::move(name)), action(std::move(action)) {}
    void press() const { action(); }
    std::string serialize() const override { return {}; }
    void deserialize(const std::string&) override {}

private:
    std::function<void()> action;
};

class TextSetting : public Setting {
public:
    TextSetting(std::string name, std::string text) : Setting(std::move(name)), text(std::move(text)) {}
    std::string get() const;
    void type(char letter);
    void eraseLast();
    void clear();
    std::string serialize() const override { return get(); }
    void deserialize(const std::string& saved) override;

private:
    static constexpr size_t LongestText = 32;

    mutable std::mutex mutex;
    std::string text;
};

class ModeSetting : public Setting {
public:
    ModeSetting(std::string name, std::vector<std::string> modes, int selected = 0) : Setting(std::move(name)), modes(std::move(modes)), selected(selected) {}
    const std::string& current() const { return modes[selected]; }
    void cycle(int direction);
    std::string serialize() const override { return current(); }
    void deserialize(const std::string& text) override;

    const std::vector<std::string> modes;
    std::atomic<int> selected;
};

class ListSetting : public Setting {
public:
    ListSetting(std::string name, std::vector<std::string> items) : Setting(std::move(name)), items(std::move(items)) {
        showWhen([] { return false; });
    }
    std::vector<std::string> getAll() const;
    int getVersion() const { return version; }
    bool add(const std::string& item);
    bool remove(const std::string& item);
    void clear();
    std::string serialize() const override;
    void deserialize(const std::string& text) override;

private:
    mutable std::mutex mutex;
    std::vector<std::string> items;
    std::atomic<int> version = 0;
};
