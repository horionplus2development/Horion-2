#include "CommandManager.h"
#include "BindCommand.h"
#include "ConfigCommand.h"
#include "EjectCommand.h"
#include "FakePlayerCommand.h"
#include "FriendCommand.h"
#include "HclipCommand.h"
#include "HelpCommand.h"
#include "ModulesCommand.h"
#include "PanicCommand.h"
#include "PositionCommand.h"
#include "SearchCommand.h"
#include "SetCommand.h"
#include "ToggleCommand.h"
#include "UnbindCommand.h"
#include "VclipCommand.h"
#include "VersionCommand.h"
#include <Actor/LocalPlayer.h>
#include <Core/Client.h>
#include <Core/Logger.h>

std::string CommandManager::lowercase(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char letter) { return static_cast<char>(std::tolower(letter)); });
    return text;
}

bool CommandManager::isCommand(std::string_view message) {
    return message.size() > 1 && message[0] == CommandManager::Prefix && std::isalpha(static_cast<unsigned char>(message[1]));
}

Command::Arguments CommandManager::splitWords(std::string_view text) {
    std::istringstream stream{ std::string(text) };
    Command::Arguments words;
    for (std::string word; stream >> word;) words.push_back(word);
    return words;
}

void CommandManager::initialize() {
    commands.push_back(std::make_unique<HelpCommand>());
    commands.push_back(std::make_unique<ModulesCommand>());
    commands.push_back(std::make_unique<ToggleCommand>());
    commands.push_back(std::make_unique<SetCommand>());
    commands.push_back(std::make_unique<BindCommand>());
    commands.push_back(std::make_unique<UnbindCommand>());
    commands.push_back(std::make_unique<ConfigCommand>());
    commands.push_back(std::make_unique<FriendCommand>());
    commands.push_back(std::make_unique<SearchCommand>());
    commands.push_back(std::make_unique<VclipCommand>());
    commands.push_back(std::make_unique<HclipCommand>());
    commands.push_back(std::make_unique<PositionCommand>());
    commands.push_back(std::make_unique<FakePlayerCommand>());
    commands.push_back(std::make_unique<PanicCommand>());
    commands.push_back(std::make_unique<VersionCommand>());
    commands.push_back(std::make_unique<EjectCommand>());
}

bool CommandManager::handleMessage(std::string_view message) {
    if (!isCommand(message)) return false;
    Command::Arguments arguments = splitWords(message.substr(1));
    const std::string name = lowercase(arguments.front());
    arguments.erase(arguments.begin());
    Command* command = find(name);
    if (!command) {
        printError("Unknown command \"" + name + "\", try " + Prefix + "help");
        return true;
    }
    if (!command->isSupported()) {
        printError(std::string(1, Prefix) + name + " does not work on this Minecraft version yet");
        return true;
    }
    try {
        command->execute(arguments);
    } catch (const std::exception& error) {
        Logger::error("The {} command failed: {}", name, error.what());
        printError("That command failed, the log has the details");
    }
    return true;
}

Command* CommandManager::find(const std::string& name) {
    for (const auto& command : commands) {
        const std::vector<std::string>& names = command->getNames();
        if (std::find(names.begin(), names.end(), name) != names.end()) return command.get();
    }
    return nullptr;
}

void CommandManager::print(const std::string& message) {
    if (LocalPlayer* player = Client::getLocalPlayer()) player->displayMessage(std::string(Gray) + "[" + Aqua + Client::Name + Gray + "] " + White + message);
}

void CommandManager::printError(const std::string& message) { print(Red + message); }
void CommandManager::printUsage(const Command& command) { printError("Usage: " + command.getUsage()); }
