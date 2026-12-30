#pragma once

#include "Command.h"
#include <Modules/Module.h>

class SetCommand : public Command {
public:
    SetCommand();
    void execute(const Arguments& arguments) override;

private:
    static Setting* findSetting(const Module& module, const Arguments& arguments, size_t& valueStart);
    static void showAll(const Module& module);
    static std::string valueOf(const Setting& setting);
    static bool change(Setting& setting, const std::string& value);
};
