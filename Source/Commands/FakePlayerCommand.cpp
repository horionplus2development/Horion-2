#include "FakePlayerCommand.h"
#include "CommandManager.h"
#include <Actor/LocalPlayer.h>
#include <Core/FakePlayers.h>
#include <Core/PlayerTick.h>
#include <Hooks/NetworkHooks.h>

FakePlayerCommand::FakePlayerCommand() : Command({ "fakeplayer" }, "<add|remove> <name>", "Adds or removes a player only you can see, that can take damage") {}

void FakePlayerCommand::execute(const Arguments& arguments) {
    const std::string action = arguments.size() >= 2 ? CommandManager::lowercase(arguments.front()) : "";
    if (action != "add" && action != "remove") {
        CommandManager::printUsage(*this);
        return;
    }
    const std::string name = join(arguments, 1);
    if (action == "add")
        add(name);
    else
        remove(name);
}

void FakePlayerCommand::add(const std::string& name) {
    if (name.size() > FakePlayers::LongestName) {
        CommandManager::printError("The name can be at most " + std::to_string(FakePlayers::LongestName) + " letters");
        return;
    }
    PlayerTick::post([name](LocalPlayer* player) {
        if (FakePlayers::exists(name))
            CommandManager::printError("There already is a fake player named " + name);
        else if (!NetworkHooks::canDeliver())
            CommandManager::printError("Still waiting for the server, try again in a few seconds");
        else if (FakePlayers::add(player, name))
            CommandManager::print("Added " + name);
        else
            CommandManager::printError("Could not add " + name);
    });
}

void FakePlayerCommand::remove(const std::string& name) {
    PlayerTick::post([name](LocalPlayer*) {
        if (FakePlayers::remove(name))
            CommandManager::print("Removed " + name);
        else
            CommandManager::printError("There is no fake player named " + name);
    });
}
