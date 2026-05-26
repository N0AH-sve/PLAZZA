#pragma once

#include <atomic>
#include <exception>
#include <functional>
#include <memory>
#include <thread>

class Thread {
  public:
    explicit Thread(std::function<void()> fn);

    ~Thread() noexcept;

    Thread(const Thread &) = delete;
    Thread &operator=(const Thread &) = delete;

    Thread(Thread &&other) noexcept;
    Thread &operator=(Thread &&other) noexcept;

    void start();

    void join();

    void detach();

    [[nodiscard]] bool isRunning() const;

    [[nodiscard]] std::thread::id getId() const;

  private:
    struct State {
        std::atomic<bool> running{false};
        std::exception_ptr exception{nullptr};
    };

    std::function<void()> _fn;
    std::thread _thread;
    std::shared_ptr<State> _state;
};
