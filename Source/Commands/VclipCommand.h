#pragma once

#include "Command.h"
#include <format>

class VclipCommand : public Command {
public:
    VclipCommand();
    void execute(const Arguments& arguments) override;

private:
    static constexpr float LargestHeight = 1000.0f;
};
