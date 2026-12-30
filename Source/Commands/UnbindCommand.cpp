#include "UnbindCommand.h"
#include "CommandManager.h"
#include <Client/ClickGui.h>
#include <Modules/ModuleManager.h>

UnbindCommand::UnbindCommand() : Command({ "unbind" }, "<module|all>", "Removes the key of a module, or of every module except the menu") {}

void UnbindCommand::execute(const Arguments& arguments) {
    if (arguments.empty()) {
        CommandManager::printUsage(*this);
        return;
    }
    const std::string name = join(arguments);
    if (CommandManager::lowercase(name) == "all") {
        unbindAll();
        return;
    }
    Module* module = ModuleManager::find(name);
    if (!module)
        CommandManager::printError("There is no module named " + name);
    else if (dynamic_cast<ClickGui*>(module))
        CommandManager::printError("The menu always needs a key, bind it to another one instead");
    else if (!module->getKeybind())
        CommandManager::print(module->getName() + " has no key");
    else {
        module->setKeybind(0);
        CommandManager::print("Unbound " + module->getName());
    }
}

void UnbindCommand::unbindAll() {
    int count = 0;
    for (const auto& module : ModuleManager::getModules()) {
        if (!module->isSupported() || !module->getKeybind() || dynamic_cast<ClickGui*>(module.get())) continue;
        module->setKeybind(0);
        ++count;
    }
    CommandManager::print(count ? "Unbound " + std::to_string(count) + (count == 1 ? " module" : " modules") : "Nothing is bound");
}
