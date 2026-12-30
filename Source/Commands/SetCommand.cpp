#include "SetCommand.h"
#include "CommandManager.h"
#include <Modules/ModuleManager.h>

SetCommand::SetCommand() : Command({ "set", "s" }, "<module> [setting] [value]", "Shows or changes the settings of a module") {}

void SetCommand::execute(const Arguments& arguments) {
    if (arguments.empty()) {
        CommandManager::printUsage(*this);
        return;
    }
    const Module* module = ModuleManager::find(arguments.front());
    if (!module) {
        CommandManager::printError("There is no module named " + arguments.front());
        return;
    }
    if (arguments.size() == 1) {
        showAll(*module);
        return;
    }
    size_t valueStart = 0;
    Setting* setting = findSetting(*module, arguments, valueStart);
    if (!setting) {
        CommandManager::printError(module->getName() + " has no setting named " + join(arguments, 1));
        return;
    }
    const std::string value = join(arguments, valueStart);
    if (!value.empty() && !change(*setting, value)) {
        CommandManager::printError(value + " does not work for " + setting->getName());
        return;
    }
    CommandManager::print(module->getName() + " " + setting->getName() + " is " + valueOf(*setting));
}

Setting* SetCommand::findSetting(const Module& module, const Arguments& arguments, size_t& valueStart) {
    for (valueStart = arguments.size(); valueStart > 1; --valueStart) {
        const std::string wanted = ModuleManager::simplify(join(Arguments(arguments.begin() + 1, arguments.begin() + valueStart)));
        for (const auto& setting : module.getSettings()) {
            const bool isChangeable = !valueOf(*setting).empty() || dynamic_cast<const TextSetting*>(setting.get());
            if (isChangeable && ModuleManager::simplify(setting->getName()) == wanted) return setting.get();
        }
    }
    return nullptr;
}

void SetCommand::showAll(const Module& module) {
    std::string settings;
    for (const auto& setting : module.getSettings()) {
        const std::string value = setting->isVisible() ? valueOf(*setting) : "";
        if (!value.empty()) settings += (settings.empty() ? "" : ", ") + setting->getName() + " [" + value + "]";
    }
    CommandManager::print(module.getName() + ": " + settings);
}

std::string SetCommand::valueOf(const Setting& setting) {
    if (const auto* slider = dynamic_cast<const SliderSetting*>(&setting)) return slider->valueText();
    if (const auto* toggle = dynamic_cast<const ToggleSetting*>(&setting)) return toggle->value ? "on" : "off";
    if (const auto* mode = dynamic_cast<const ModeSetting*>(&setting)) return mode->current();
    if (const auto* text = dynamic_cast<const TextSetting*>(&setting)) return text->get();
    return {};
}

bool SetCommand::change(Setting& setting, const std::string& value) {
    const std::string simple = ModuleManager::simplify(value);
    if (auto* slider = dynamic_cast<SliderSetting*>(&setting)) {
        const std::optional<float> number = parseNumber(value);
        if (number) slider->set(*number);
        return number.has_value();
    }
    if (auto* toggle = dynamic_cast<ToggleSetting*>(&setting)) {
        if (simple != "on" && simple != "off") return false;
        toggle->value = simple == "on";
        return true;
    }
    if (auto* mode = dynamic_cast<ModeSetting*>(&setting)) {
        const auto match = std::find_if(mode->modes.begin(), mode->modes.end(), [&simple](const std::string& name) { return ModuleManager::simplify(name) == simple; });
        if (match != mode->modes.end()) mode->selected = static_cast<int>(match - mode->modes.begin());
        return match != mode->modes.end();
    }
    setting.deserialize(value);
    return true;
}
