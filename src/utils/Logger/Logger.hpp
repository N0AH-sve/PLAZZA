#pragma once
#include <fstream>
#include <mutex>
#include <string>

namespace plazza::utils {

class Logger {
  public:
    static Logger& getInstance();

    void setLogFile(const std::string& filename);
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

  private:
    Logger() = default;
    ~Logger();

    void log(const char* level, const std::string& message);

    std::ofstream _file;
    std::mutex _mutex;
};

}  // namespace plazza::utils
