#pragma once

#include <sys/types.h>

#include <csignal>
#include <functional>

class Process {
  public:
    explicit Process(std::function<void()> fn);

    ~Process() noexcept;

    Process(const Process &) = delete;
    Process &operator=(const Process &) = delete;

    Process(Process &&other) noexcept;
    Process &operator=(Process &&other) noexcept;

    void start();

    void wait();

    [[nodiscard]] bool isRunning();

    [[nodiscard]] pid_t getPid() const;

    void kill(int signal = SIGTERM) const;

  private:
    std::function<void()> _fn;
    pid_t _pid{-1};
    bool _started{false};
    bool _reaped{false};

    void _reapIfDone();
    void _terminate();
};
