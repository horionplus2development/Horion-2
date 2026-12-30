#include "FriendCommand.h"
#include "CommandManager.h"
#include <Core/Friends.h>

FriendCommand::FriendCommand() : Command({ "friend", "f" }, "<add|remove> <name> or list", "Chooses which players your modules leave alone") {}

void FriendCommand::execute(const Arguments& arguments) {
    const std::string action = arguments.empty() ? "" : CommandManager::lowercase(arguments.front());
    if (action == "list" && arguments.size() == 1) {
        const std::set<std::string> friends = Friends::getAll();
        CommandManager::print(friends.empty() ? "You have no friends added" : "Friends: " + join(Arguments(friends.begin(), friends.end()), 0, ", "));
        return;
    }
    if (arguments.size() < 2 || (action != "add" && action != "remove")) {
        CommandManager::printUsage(*this);
        return;
    }
    const std::string name = join(arguments, 1);
    if (action == "add")
        CommandManager::print(Friends::add(name) ? "Added " + name : name + " already is a friend");
    else
        CommandManager::print(Friends::remove(name) ? "Removed " + name : name + " is not a friend");
}
