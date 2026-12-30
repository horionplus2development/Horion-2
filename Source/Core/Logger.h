#pragma once

#include <windows.h>
#include <chrono>
#include <filesystem>
#include <format>
#include <fstream>
#include <mutex>
#include <string>
#include <string_view>

class Logger {
public:
    static void open(const std::filesystem::path& file);
    static void close();

    template <typename... Arguments> static void info(std::format_string<Arguments...> format, Arguments&&... arguments) {
        write("INFO", std::format(format, std::forward<Arguments>(arguments)...));
    }

    template <typename... Arguments> static void error(std::format_string<Arguments...> format, Arguments&&... arguments) {
        write("ERROR", std::format(format, std::forward<Arguments>(arguments)...));
    }

private:
    static void write(std::string_view level, const std::string& message);

    static inline std::mutex mutex;
    static inline std::ofstream output;
};
