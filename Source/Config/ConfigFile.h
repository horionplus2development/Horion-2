#pragma once

#include <Modules/Module.h>
#include <algorithm>
#include <cctype>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

class ConfigFile {
public:
    static void load();
    static void saveIfChanged();

    static bool isValidName(const std::string& name);
    static std::vector<std::string> list();
    static std::string loadedName();
    static bool saveAs(const std::string& name);
    static bool loadFrom(const std::string& name);

private:
    static constexpr const char* FileName = "Config.txt";
    static constexpr const char* LatestFileName = "Config 26.71.txt";
    static constexpr const char* DefaultName = "default";
    static constexpr const char* NamedFolder = "Configs";
    static constexpr const char* Extension = ".txt";
    static constexpr const char* TemporaryExtension = ".tmp";
    static constexpr size_t LongestName = 32;
    static constexpr const char* PanelSection = "Panels";
    static constexpr const char* ConfigSection = "Config";
    static constexpr const char* LoadedKey = "Loaded";
    static constexpr const char* EnabledKey = "Enabled";
    static constexpr const char* BindKey = "Bind";
    using Section = std::map<std::string, std::string>;
    using Document = std::map<std::string, Section>;

    static Document collect();
    static void restoreModule(const Section& section, Module& module);
    static std::string write(const Document& document);
    static Document parse(std::istream& input);
    static std::filesystem::path path();
    static std::filesystem::path namedFolder();
    static std::filesystem::path namedFile(const std::string& name);
    static std::optional<Document> readFile(const std::filesystem::path& path);
    static bool writeFile(const std::filesystem::path& path, const std::string& text);

    static inline std::string lastSaved;
    static inline Shared<std::string> loaded;
};
