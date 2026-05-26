#pragma once

#include <exception>
#include <string>
#include <utility>

namespace shared::exception {

class AException : public std::exception {
  public:
    explicit AException(std::string message) : _message(std::move(message)) {}

    [[nodiscard]] const char* what() const noexcept override {
        return _message.c_str();
    }

  private:
    std::string _message;
};

}  // namespace shared::exception
