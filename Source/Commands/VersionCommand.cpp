#include "VersionCommand.h"
#include "CommandManager.h"
#include <Core/Client.h>

VersionCommand::VersionCommand() : Command({ "version" }, "", "Shows the Minecraft version the client found") {}

void VersionCommand::execute(const Arguments&) { CommandManager::print(std::string(Client::Name) + " on Minecraft " + GameVersion::text()); }
