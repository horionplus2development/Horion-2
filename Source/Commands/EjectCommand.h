#pragma once

#include "Command.h"

class EjectCommand : public Command {
public:
    EjectCommand();
    void execute(const Arguments& arguments) override;
};
