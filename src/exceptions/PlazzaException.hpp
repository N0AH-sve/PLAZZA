#pragma once

#include <cstring>
#include <exception>
#include <string>

class PlazzaException : public std::exception {
  public:
    explicit PlazzaException(std::string msg) : _msg(std::move(msg)) {}

    PlazzaException(const std::string &msg, const int err)
        : _msg(msg + ": " + std::strerror(err)) {}

    [[nodiscard]] const char *what() const noexcept override {
        return _msg.c_str();
    }

  private:
    std::string _msg;
};
