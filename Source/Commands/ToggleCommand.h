#pragma once

#include "Command.h"

class ToggleCommand : public Command {
public:
    ToggleCommand();
    void execute(const Arguments& arguments) override;
};
