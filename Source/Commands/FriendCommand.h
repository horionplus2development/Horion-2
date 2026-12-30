#pragma once

#include "Command.h"

class FriendCommand : public Command {
public:
    FriendCommand();
    void execute(const Arguments& arguments) override;
};
