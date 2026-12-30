#pragma once

#include "Command.h"

class ConfigCommand : public Command {
public:
    ConfigCommand();
    void execute(const Arguments& arguments) override;

private:
    static void saveLoaded();
    static void save(const std::string& name);
    static void load(const std::string& name);
    static void list();
};
