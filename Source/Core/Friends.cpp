#include "Friends.h"
#include "DataFolder.h"
#include "Logger.h"
#include <Actor/Actor.h>
#include <Game/GameText.h>

std::string Friends::keyFor(std::string name) {
    std::transform(name.begin(), name.end(), name.begin(), [](unsigned char letter) { return static_cast<char>(std::tolower(letter)); });
    return name;
}

void Friends::save() {
    std::ofstream output(DataFolder::path() / FileName, std::ios::trunc);
    for (const std::string& name : names) output << name << '\n';
    if (!output.flush()) Logger::error("Could not save {}", FileName);
}

void Friends::load() {
    std::lock_guard lock(mutex);
    std::ifstream input(DataFolder::path() / FileName);
    for (std::string line; std::getline(input, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) names.insert(keyFor(line));
    }
}

bool Friends::contains(const std::string& name) {
    std::lock_guard lock(mutex);
    return names.contains(keyFor(name));
}

bool Friends::isEnemy(Actor* actor) { return actor->isPlayer() && actor->isAlive() && !contains(GameText::plainName(actor->getNameTag())); }

bool Friends::toggle(const std::string& name) {
    std::lock_guard lock(mutex);
    const std::string key = keyFor(name);
    const bool added = names.insert(key).second;
    if (!added) names.erase(key);
    save();
    return added;
}

bool Friends::add(const std::string& name) {
    std::lock_guard lock(mutex);
    const bool added = names.insert(keyFor(name)).second;
    if (added) save();
    return added;
}

bool Friends::remove(const std::string& name) {
    std::lock_guard lock(mutex);
    const bool removed = names.erase(keyFor(name)) > 0;
    if (removed) save();
    return removed;
}

std::set<std::string> Friends::getAll() {
    std::lock_guard lock(mutex);
    return names;
}
