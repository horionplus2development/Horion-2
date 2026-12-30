#pragma once

#include "Command.h"
#include <algorithm>
#include <cctype>
#include <exception>
#include <memory>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

class CommandManager {
public:
    static constexpr char Prefix = '.';

    static std::string lowercase(std::string text);
    static void initialize();
    static bool handleMessage(std::string_view message);

    static void print(const std::string& message);
    static void printError(const std::string& message);
    static void printUsage(const Command& command);

    static const std::vector<std::unique_ptr<Command>>& getCommands() { return commands; }
    static Command* find(const std::string& name);

    static constexpr const char* Gray = "\302\2477";
    static constexpr const char* Aqua = "\302\247b";
    static constexpr const char* Red = "\302\247c";
    static constexpr const char* Green = "\302\247a";
    static constexpr const char* White = "\302\247f";

private:
    static bool isCommand(std::string_view message);
    static Command::Arguments splitWords(std::string_view text);

    static inline std::vector<std::unique_ptr<Command>> commands;
};
