#pragma once

#include "Command.h"

class VersionCommand : public Command {
public:
    VersionCommand();
    void execute(const Arguments& arguments) override;
};
