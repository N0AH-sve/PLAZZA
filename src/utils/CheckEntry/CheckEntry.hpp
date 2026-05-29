#pragma once
#include <sys/poll.h>

namespace plazza::utils {
class CheckEntry {
  public:
    CheckEntry();
    ~CheckEntry() = default;
    bool run();

  private:
    pollfd _pfd{};
};
}  // namespace plazza::utils
