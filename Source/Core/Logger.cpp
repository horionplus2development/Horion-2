#include "Logger.h"

void Logger::open(const std::filesystem::path& file) {
    std::lock_guard lock(mutex);
    output.open(file, std::ios::trunc);
}

void Logger::close() {
    std::lock_guard lock(mutex);
    output.close();
}

void Logger::write(std::string_view level, const std::string& message) {
    const auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
    const std::string line = std::format("[{:%H:%M:%S}] [{}] {}\n", now, level, message);
    OutputDebugStringA(line.c_str());
    std::lock_guard lock(mutex);
    if (output.is_open()) output << line << std::flush;
}
