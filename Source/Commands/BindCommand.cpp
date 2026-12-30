#include "BindCommand.h"
#include "CommandManager.h"
#include <Client/ClickGui.h>
#include <Input/KeyNames.h>
#include <Modules/ModuleManager.h>

BindCommand::BindCommand() : Command({ "bind", "b" }, "<module> <key|none> or list", "Sets the key that turns a module on and off") {}

void BindCommand::execute(const Arguments& arguments) {
    if (arguments.empty() || arguments.size() > 2) {
        CommandManager::printUsage(*this);
        return;
    }
    if (arguments.size() == 1 && CommandManager::lowercase(arguments.front()) == "list") {
        showAll();
        return;
    }
    Module* module = ModuleManager::find(arguments.front());
    if (!module)
        CommandManager::printError("There is no module named " + arguments.front());
    else if (arguments.size() == 2)
        bind(*module, arguments[1]);
    else
        CommandManager::print(module->getName() + " is bound to " + KeyNames::nameOf(module->getKeybind()));
}

void BindCommand::showAll() {
    std::string binds;
    for (const auto& module : ModuleManager::getModules()) {
        if (module->isSupported() && module->getKeybind()) binds += (binds.empty() ? "" : ", ") + module->getName() + " [" + KeyNames::nameOf(module->getKeybind()) + "]";
    }
    CommandManager::print(binds.empty() ? "Nothing is bound" : binds);
}

void BindCommand::bind(Module& module, const std::string& keyName) {
    const std::optional<int> key = KeyNames::fromName(keyName);
    if (!key || *key == VK_ESCAPE) {
        CommandManager::printError("There is no key named " + keyName + ", try something like R, F6, Num1, LShift or none");
        return;
    }
    if (*key == VK_END) {
        CommandManager::printError("End already unloads the client, pick another key");
        return;
    }
    if (*key == 0 && dynamic_cast<ClickGui*>(&module)) {
        CommandManager::printError("The menu always needs a key, bind it to another one instead");
        return;
    }
    module.setKeybind(*key);
    CommandManager::print(*key ? "Bound " + module.getName() + " to " + KeyNames::nameOf(*key) : "Unbound " + module.getName());
}
