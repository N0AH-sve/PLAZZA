#pragma once
#include <sys/poll.h>

namespace plazza::utils {
class CheckEntry {
  public:
    explicit CheckEntry(int fd);
    ~CheckEntry() = default;
    bool run();

  private:
    pollfd _pfd{};
};
}  // namespace plazza::utils
