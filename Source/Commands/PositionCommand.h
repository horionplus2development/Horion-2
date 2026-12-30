#pragma once

#include "Command.h"
#include <format>

class PositionCommand : public Command {
public:
    PositionCommand();
    void execute(const Arguments& arguments) override;
};
