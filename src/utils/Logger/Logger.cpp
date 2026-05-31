#include "Logger.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>

namespace plazza::utils {

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

Logger::~Logger() {
    if (_file.is_open()) {
        _file.close();
    }
}

void Logger::setLogFile(const std::string& filename) {
    std::lock_guard lock(_mutex);
    if (_file.is_open()) {
        _file.close();
    }
    _file.open(filename, std::ios::app);
}

void Logger::log(const char* level, const std::string& message) {
    const std::scoped_lock lock(_mutex);
    const auto now = std::chrono::system_clock::now();
    const auto time = std::chrono::system_clock::to_time_t(now);
    const auto milliseconds =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) %
        1000;

    std::ostringstream oss;
    oss << '[' << std::put_time(std::localtime(&time), "%H:%M:%S") << '.'
        << std::setfill('0') << std::setw(3) << milliseconds.count() << "] ["
        << level << "] " << message;
    const std::string line = oss.str();

    std::cout << line << '\n';
    if (_file.is_open()) {
        _file << line << '\n' << std::flush;
    }
}

void Logger::info(const std::string& message) { log("INFO", message); }
void Logger::warning(const std::string& message) { log("WARNING", message); }
void Logger::error(const std::string& message) { log("ERROR", message); }

}  // namespace plazza::utils
