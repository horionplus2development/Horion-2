#pragma once

#include "Command.h"

class HelpCommand : public Command {
public:
    HelpCommand();
    void execute(const Arguments& arguments) override;

private:
    static void show(const Command& command);
};
