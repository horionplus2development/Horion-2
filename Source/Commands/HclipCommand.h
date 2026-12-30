#pragma once

#include "Command.h"
#include <format>

class HclipCommand : public Command {
public:
    HclipCommand();
    void execute(const Arguments& arguments) override;

private:
    static constexpr float LargestDistance = 1000.0f;
};
