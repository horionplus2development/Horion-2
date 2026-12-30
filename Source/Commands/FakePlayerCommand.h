#pragma once

#include "Command.h"

class FakePlayerCommand : public Command {
public:
    FakePlayerCommand();
    void execute(const Arguments& arguments) override;

private:
    static void add(const std::string& name);
    static void remove(const std::string& name);
};
