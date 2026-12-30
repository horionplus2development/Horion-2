#pragma once

#include "Module.h"
#include <memory>
#include <string>
#include <vector>

class ModuleManager {
public:
    static void initialize();
    static void disableAll();
    static void handleKeybind(int key);
    static Module* find(const std::string& name);
    static std::string simplify(const std::string& text);

    static const std::vector<std::unique_ptr<Module>>& getModules() { return modules; }

    template <typename Type> static Type* get() {
        for (const auto& module : modules) {
            if (auto* match = dynamic_cast<Type*>(module.get())) return match;
        }
        return nullptr;
    }

    template <typename... Parameters, typename... Arguments> static void dispatch(void (Module::*event)(Parameters...), Arguments&&... arguments) {
        for (const auto& module : modules) {
            if (!module->isEnabled()) continue;
            try {
                (module.get()->*event)(arguments...);
            } catch (...) { disableFaulty(*module); }
        }
    }

private:
    static void disableFaulty(Module& module);

    static inline std::vector<std::unique_ptr<Module>> modules;
};
