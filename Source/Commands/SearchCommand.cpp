#include "SearchCommand.h"
#include "CommandManager.h"
#include <Modules/ModuleManager.h>
#include <Render/Search.h>

SearchCommand::SearchCommand() : Command({ "search" }, "<add|remove|set|clear|list> [blocks]", "Changes which blocks Search highlights, shulker means every color") {}

void SearchCommand::execute(const Arguments& arguments) {
    Search* search = ModuleManager::get<Search>();
    const std::string action = arguments.empty() ? "" : CommandManager::lowercase(arguments.front());
    const bool adds = action == "add" || action == "set";
    const bool needsBlocks = adds || action == "remove";
    if (!search || (!needsBlocks && action != "clear" && action != "list") || (needsBlocks && arguments.size() < 2)) {
        CommandManager::printUsage(*this);
        return;
    }
    if (action == "clear" || action == "set") search->getBlocks().clear();
    if (needsBlocks) change(*search, arguments, adds);
    if (action == "clear") CommandManager::print("Cleared the search list");
    if (action != "list") return;
    const std::vector<std::string> blocks = search->getBlocks().getAll();
    CommandManager::print(blocks.empty() ? "The search list is empty" : "Searching for " + join(blocks, 0, ", "));
}

std::string SearchCommand::blockName(const std::string& typed) {
    const std::string name = CommandManager::lowercase(typed);
    const std::string plain = name.substr(name.find(':') + 1);
    return plain == "shulker" ? "shulker_box" : plain;
}

void SearchCommand::change(Search& search, const Arguments& arguments, bool adds) {
    std::vector<std::string> changed;
    std::vector<std::string> skipped;
    for (size_t index = 1; index < arguments.size(); ++index) {
        const std::string name = blockName(arguments[index]);
        const bool applied = !name.empty() && (adds ? search.getBlocks().add(name) : search.getBlocks().remove(name));
        (applied ? changed : skipped).push_back(name);
    }
    if (!changed.empty()) CommandManager::print((adds ? "Now searching for " : "No longer searching for ") + join(changed, 0, ", "));
    if (!skipped.empty()) CommandManager::printError((adds ? "Already on the list: " : "Not on the list: ") + join(skipped, 0, ", "));
}
