#include "HelpCommand.h"
#include "CommandManager.h"

HelpCommand::HelpCommand() : Command({ "help", "h" }, "[command]", "Shows every command, or how to use one") {}

void HelpCommand::execute(const Arguments& arguments) {
    if (arguments.empty()) {
        for (const auto& command : CommandManager::getCommands()) {
            if (command->isSupported()) show(*command);
        }
        return;
    }
    const std::string typed = CommandManager::lowercase(arguments.front());
    const Command* command = CommandManager::find(typed.starts_with(CommandManager::Prefix) ? typed.substr(1) : typed);
    if (command)
        show(*command);
    else
        CommandManager::printError("There is no command named " + arguments.front());
}

void HelpCommand::show(const Command& command) { CommandManager::print(command.getUsage() + " - " + command.getDescription()); }
