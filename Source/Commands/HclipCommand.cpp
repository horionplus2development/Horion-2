#include "HclipCommand.h"
#include "CommandManager.h"
#include <Actor/LocalPlayer.h>
#include <Core/PlayerTick.h>

HclipCommand::HclipCommand() : Command({ "hclip" }, "<distance>", "Moves you forward, or back with a negative distance") {}

void HclipCommand::execute(const Arguments& arguments) {
    const std::optional<float> distance = arguments.size() == 1 ? parseNumber(arguments.front()) : std::nullopt;
    if (!distance) {
        CommandManager::printUsage(*this);
        return;
    }
    if (std::abs(*distance) > LargestDistance) {
        CommandManager::printError(std::format("The distance can be at most {:g} blocks", LargestDistance));
        return;
    }
    PlayerTick::post([blocks = *distance](LocalPlayer* player) {
        player->moveBy(Angle::lookDirection(0.0f, player->getYaw()) * blocks);
        CommandManager::print(std::format("Moved {:g} blocks", blocks));
    });
}
