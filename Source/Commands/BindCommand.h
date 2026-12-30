#pragma once

#include "Command.h"

class Module;

class BindCommand : public Command {
public:
    BindCommand();
    void execute(const Arguments& arguments) override;

private:
    static void showAll();
    static void bind(Module& module, const std::string& keyName);
};
