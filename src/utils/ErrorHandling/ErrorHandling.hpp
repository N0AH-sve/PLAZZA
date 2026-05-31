#pragma once

#include <cstddef>
#include <optional>

namespace plazza::utils {

struct programArgv {
    double multiplier;
    std::size_t nbCook;
    std::size_t cookingTime;
};

class ErrorHandling {
  public:
    ErrorHandling() = delete;
    ~ErrorHandling() = delete;

    static std::optional<programArgv> check_argument(int argc, char** argv);
};
}  // namespace plazza::utils
