#include "ToggleCommand.h"
#include "CommandManager.h"
#include <Client/ClickGui.h>
#include <Modules/ModuleManager.h>

ToggleCommand::ToggleCommand() : Command({ "toggle", "t" }, "<module> [on|off]", "Turns a module on or off") {}

void ToggleCommand::execute(const Arguments& arguments) {
    const std::string state = arguments.size() == 2 ? CommandManager::lowercase(arguments[1]) : "";
    if (arguments.empty() || arguments.size() > 2 || (arguments.size() == 2 && state != "on" && state != "off")) {
        CommandManager::printUsage(*this);
        return;
    }
    Module* module = ModuleManager::find(arguments.front());
    if (!module || dynamic_cast<ClickGui*>(module)) {
        CommandManager::printError(module ? "Open the menu with its key" : "There is no module named " + arguments.front());
        return;
    }
    module->setEnabled(state.empty() ? !module->isEnabled() : state == "on");
    CommandManager::print(module->getName() + " is now " + (module->isEnabled() ? "on" : "off"));
}
