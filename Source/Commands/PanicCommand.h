#pragma once

#include "Command.h"

class PanicCommand : public Command {
public:
    PanicCommand();
    void execute(const Arguments& arguments) override;
};
