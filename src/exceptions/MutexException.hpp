#pragma once

#include <exception>
#include <string>

namespace plazza {

/// Exception thrown by Mutex on any locking or unlocking failure.
class MutexException : public std::exception {
  public:
    explicit MutexException(const std::string &msg) : _msg("MutexException: " + msg) {}

    const char *what() const noexcept override { return _msg.c_str(); }

  private:
    std::string _msg;
};

}  // namespace plazza
