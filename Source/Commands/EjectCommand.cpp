#include "EjectCommand.h"
#include "CommandManager.h"
#include <Core/Client.h>

EjectCommand::EjectCommand() : Command({ "eject" }, "", "Unloads the client") {}

void EjectCommand::execute(const Arguments&) {
    CommandManager::print("Unloading");
    Client::requestUnload();
}
