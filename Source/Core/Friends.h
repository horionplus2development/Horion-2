#pragma once

#include <algorithm>
#include <cctype>
#include <fstream>
#include <mutex>
#include <set>
#include <string>

class Actor;

class Friends {
public:
    static void load();
    static bool contains(const std::string& name);
    static bool isEnemy(Actor* actor);
    static bool toggle(const std::string& name);
    static bool add(const std::string& name);
    static bool remove(const std::string& name);
    static std::set<std::string> getAll();

private:
    static constexpr const char* FileName = "Friends.txt";

    static std::string keyFor(std::string name);
    static void save();

    static inline std::mutex mutex;
    static inline std::set<std::string> names;
};
