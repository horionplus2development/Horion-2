#include "ModulesCommand.h"
#include "CommandManager.h"
#include <Modules/ModuleManager.h>

ModulesCommand::ModulesCommand() : Command({ "modules", "m" }, "[category]", "Lists the modules, the ones that are on are green") {}

void ModulesCommand::execute(const Arguments& arguments) {
    const std::string wanted = arguments.empty() ? "" : CommandManager::lowercase(arguments.front());
    bool isKnown = false;
    for (const auto& [category, title] : Categories) {
        if (!wanted.empty() && CommandManager::lowercase(title) != wanted) continue;
        show(category, title);
        isKnown = true;
    }
    if (!isKnown) CommandManager::printError("There is no category named " + arguments.front());
}

void ModulesCommand::show(Category category, const std::string& title) {
    std::string names;
    for (const auto& module : ModuleManager::getModules()) {
        if (module->getCategory() != category || !module->isSupported()) continue;
        names += names.empty() ? "" : std::string(CommandManager::Gray) + ", ";
        names += (module->isEnabled() ? CommandManager::Green : CommandManager::White) + module->getName();
    }
    if (!names.empty()) CommandManager::print(CommandManager::Aqua + title + ": " + names);
}
