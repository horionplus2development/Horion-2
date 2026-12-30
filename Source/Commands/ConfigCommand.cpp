#include "ConfigCommand.h"
#include "CommandManager.h"
#include <Config/ConfigFile.h>

ConfigCommand::ConfigCommand() : Command({ "config", "c" }, "<save/load/list> [name]", "Saves and loads your settings") {}

void ConfigCommand::execute(const Arguments& arguments) {
    const std::string action = arguments.empty() ? std::string() : CommandManager::lowercase(arguments[0]);
    if (action == "list" && arguments.size() == 1) {
        list();
        return;
    }
    if (action == "save" && arguments.size() == 1) {
        saveLoaded();
        return;
    }
    const bool isKnown = action == "save" || action == "load";
    if (!isKnown || arguments.size() != 2) {
        CommandManager::printUsage(*this);
        return;
    }
    const std::string& name = arguments[1];
    if (!ConfigFile::isValidName(name))
        CommandManager::printError("Names can only use letters, numbers, - and _, up to 32 characters");
    else if (action == "save")
        save(name);
    else
        load(name);
}

void ConfigCommand::saveLoaded() {
    const std::string name = ConfigFile::loadedName();
    if (name.empty())
        CommandManager::printError("No config is loaded, so give it a name");
    else
        save(name);
}

void ConfigCommand::save(const std::string& name) {
    if (ConfigFile::saveAs(name))
        CommandManager::print("Saved config " + name);
    else
        CommandManager::printError("Could not save config " + name);
}

void ConfigCommand::load(const std::string& name) {
    if (ConfigFile::loadFrom(name))
        CommandManager::print("Loaded config " + name);
    else
        CommandManager::printError("There is no config called " + name);
}

void ConfigCommand::list() {
    std::string names;
    for (const std::string& name : ConfigFile::list()) names += (names.empty() ? "" : ", ") + name;
    CommandManager::print(names.empty() ? "No saved configs yet" : "Configs: " + names);
}
