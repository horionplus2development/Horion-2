#pragma once

#include "Command.h"
#include <Modules/Module.h>

class ModulesCommand : public Command {
public:
    ModulesCommand();
    void execute(const Arguments& arguments) override;

private:
    static void show(Category category, const std::string& title);
};
