#include "PanicCommand.h"
#include "CommandManager.h"
#include <Modules/ModuleManager.h>

PanicCommand::PanicCommand() : Command({ "panic" }, "", "Turns every module off") {}

void PanicCommand::execute(const Arguments&) {
    ModuleManager::disableAll();
    CommandManager::print("Turned every module off");
}
