#include "VclipCommand.h"
#include "CommandManager.h"
#include <Actor/LocalPlayer.h>
#include <Core/PlayerTick.h>

VclipCommand::VclipCommand() : Command({ "vclip" }, "<height>", "Moves you up, or down with a negative height") {}

void VclipCommand::execute(const Arguments& arguments) {
    const std::optional<float> height = arguments.size() == 1 ? parseNumber(arguments.front()) : std::nullopt;
    if (!height) {
        CommandManager::printUsage(*this);
        return;
    }
    if (std::abs(*height) > LargestHeight) {
        CommandManager::printError(std::format("The height can be at most {:g} blocks", LargestHeight));
        return;
    }
    PlayerTick::post([distance = *height](LocalPlayer* player) {
        player->moveBy({ 0.0f, distance, 0.0f });
        CommandManager::print(std::format("Moved {:g} blocks", distance));
    });
}
