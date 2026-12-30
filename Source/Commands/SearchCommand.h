#pragma once

#include "Command.h"

class Search;

class SearchCommand : public Command {
public:
    SearchCommand();
    void execute(const Arguments& arguments) override;

private:
    static std::string blockName(const std::string& typed);
    static void change(Search& search, const Arguments& arguments, bool adds);
};
