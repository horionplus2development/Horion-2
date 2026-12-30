#include "ConfigFile.h"
#include <Core/DataFolder.h>
#include <Memory/GameVersion.h>
#include <Core/Logger.h>
#include <Core/Shared.h>
#include <Interface/ClickGuiScreen.h>
#include <Modules/ModuleManager.h>

ConfigFile::Document ConfigFile::collect() {
    Document document;
    for (const auto& module : ModuleManager::getModules()) {
        Section& section = document[module->getName()];
        section[EnabledKey] = module->isEnabled() ? "on" : "off";
        section[BindKey] = std::to_string(module->getKeybind());
        for (const auto& setting : module->getSettings()) section[setting->getName()] = setting->serialize();
    }
    document[PanelSection] = ClickGuiScreen::saveLayout();
    return document;
}

void ConfigFile::restoreModule(const Section& section, Module& module) {
    for (const auto& setting : module.getSettings()) {
        const auto saved = section.find(setting->getName());
        if (saved != section.end()) setting->deserialize(saved->second);
    }
    const auto bind = section.find(BindKey);
    int key = module.getKeybind();
    if (bind != section.end()) std::from_chars(bind->second.data(), bind->second.data() + bind->second.size(), key);
    module.setKeybind(key);
    const auto enabled = section.find(EnabledKey);
    if (enabled != section.end()) module.setEnabled(enabled->second == "on");
}

std::string ConfigFile::write(const Document& document) {
    std::string text;
    for (const auto& [name, section] : document) {
        text += "[" + name + "]\n";
        for (const auto& [key, value] : section) text += key + "=" + value + "\n";
        text += "\n";
    }
    return text;
}

ConfigFile::Document ConfigFile::parse(std::istream& input) {
    Document document;
    Section* section = nullptr;
    for (std::string line; std::getline(input, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const size_t separator = line.find('=');
        if (line.size() > 2 && line.front() == '[' && line.back() == ']')
            section = &document[line.substr(1, line.size() - 2)];
        else if (section && separator != std::string::npos)
            (*section)[line.substr(0, separator)] = line.substr(separator + 1);
    }
    return document;
}

std::filesystem::path ConfigFile::path() { return DataFolder::path() / (GameVersion::isLatest() ? LatestFileName : FileName); }
std::filesystem::path ConfigFile::namedFolder() { return DataFolder::path() / NamedFolder; }
std::filesystem::path ConfigFile::namedFile(const std::string& name) { return namedFolder() / (name + Extension); }

std::optional<ConfigFile::Document> ConfigFile::readFile(const std::filesystem::path& path) {
    std::ifstream input(path);
    if (!input) return std::nullopt;
    Document document = parse(input);
    for (const auto& module : ModuleManager::getModules()) {
        const auto section = document.find(module->getName());
        if (section != document.end()) restoreModule(section->second, *module);
    }
    const auto panels = document.find(PanelSection);
    if (panels != document.end()) ClickGuiScreen::loadLayout(panels->second);
    return document;
}

bool ConfigFile::writeFile(const std::filesystem::path& path, const std::string& text) {
    std::filesystem::path temporary = path;
    temporary.replace_extension(TemporaryExtension);
    {
        std::ofstream output(temporary, std::ios::trunc);
        output << text;
        if (!output.flush()) {
            Logger::error("Could not save {}", path.filename().string());
            return false;
        }
    }
    std::error_code error;
    std::filesystem::rename(temporary, path, error);
    if (error) Logger::error("Could not replace {}: {}", path.filename().string(), error.message());
    return !error;
}

void ConfigFile::load() {
    std::optional<Document> document = readFile(path());
    const std::string name = document ? (*document)[ConfigSection][LoadedKey] : std::string();
    std::error_code error;
    if (isValidName(name) && std::filesystem::exists(namedFile(name), error))
        loaded.set(name);
    else if (!loadFrom(DefaultName))
        saveAs(DefaultName);
}

void ConfigFile::saveIfChanged() {
    Document document = collect();
    if (const std::string name = loaded.get(); !name.empty()) document[ConfigSection][LoadedKey] = name;
    const std::string text = write(document);
    if (text != lastSaved && writeFile(path(), text)) lastSaved = text;
}

bool ConfigFile::isValidName(const std::string& name) {
    const auto isAllowed = [](unsigned char letter) { return std::isalnum(letter) || letter == '-' || letter == '_'; };
    return !name.empty() && name.size() <= LongestName && std::all_of(name.begin(), name.end(), isAllowed);
}

std::vector<std::string> ConfigFile::list() {
    std::vector<std::string> names;
    std::error_code error;
    for (const auto& file : std::filesystem::directory_iterator(namedFolder(), error)) {
        if (file.path().extension() == Extension) names.push_back(file.path().stem().string());
    }
    return names;
}

std::string ConfigFile::loadedName() { return loaded.get(); }

bool ConfigFile::saveAs(const std::string& name) {
    std::error_code error;
    std::filesystem::create_directories(namedFolder(), error);
    if (!writeFile(namedFile(name), write(collect()))) return false;
    loaded.set(name);
    return true;
}

bool ConfigFile::loadFrom(const std::string& name) {
    if (!readFile(namedFile(name))) return false;
    loaded.set(name);
    return true;
}
