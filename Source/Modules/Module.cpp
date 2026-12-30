#include "Module.h"

Module::Module(std::string name, std::string description, Category category, int keybind)
    : name(std::move(name)), description(std::move(description)), category(category), keybind(keybind) {
    hidden = add<ToggleSetting>("Hidden", category == Category::Client || category == Category::Render);
}

void Module::setEnabled(bool state) {
    if ((state && !isSupported()) || enabled.exchange(state) == state) return;
    Notifications::announce(*this);
    if (state)
        onEnable();
    else
        onDisable();
}

bool Module::isDue(int& ticksLeft) {
    ticksLeft = std::max(0, ticksLeft - 1);
    return ticksLeft == 0;
}

void Module::resetSliders() {
    for (const auto& setting : settings) {
        if (auto* slider = dynamic_cast<SliderSetting*>(setting.get())) slider->reset();
    }
}

std::string Module::getStatus() const {
    std::lock_guard lock(statusMutex);
    return status;
}

void Module::setStatus(std::string text) {
    std::lock_guard lock(statusMutex);
    status = std::move(text);
}
