#pragma once

#include "Command.h"

class UnbindCommand : public Command {
public:
    UnbindCommand();
    void execute(const Arguments& arguments) override;

private:
    static void unbindAll();
};
