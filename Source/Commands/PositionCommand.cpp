#include "PositionCommand.h"
#include "CommandManager.h"
#include <Actor/LocalPlayer.h>
#include <Core/PlayerTick.h>

PositionCommand::PositionCommand() : Command({ "position", "pos" }, "", "Shows where you are") {}

void PositionCommand::execute(const Arguments&) {
    PlayerTick::post([](LocalPlayer* player) {
        const Vec3 position = player->getPosition();
        CommandManager::print(std::format("You are at {:.1f}, {:.1f}, {:.1f}", position.x, position.y - Actor::EyeHeight, position.z));
    });
}
