#pragma once

#include <cstring>
#include <exception>
#include <string>

class ProcessException : public std::exception {
  public:
    explicit ProcessException(std::string msg) : _msg(std::move(msg)) {}

    ProcessException(const std::string &msg, const int err)
        : _msg(msg + ": " + std::strerror(err)) {}

    [[nodiscard]] const char *what() const noexcept override {
        return _msg.c_str();
    }

  private:
    std::string _msg;
};
