#pragma once

#include <atomic>
#include <concepts>
#include <exception>
#include <functional>
#include <memory>
#include <thread>

class Thread {
  public:
    template <typename F, typename... Args>
        requires(!std::same_as<std::decay_t<F>, Thread>)
    explicit Thread(F &&fn, Args &&...args)
        : _fn(makeCallable(std::forward<F>(fn), std::forward<Args>(args)...)),
          _state(std::make_shared<State>()) {}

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

    template <typename F, typename... Args>
    static std::function<void()> makeCallable(F &&fn, Args &&...args) {
        auto shared = std::make_shared<std::decay_t<F>>(std::forward<F>(fn));
        return [shared, ... args = std::forward<Args>(args)]() mutable {
            std::invoke(*shared, std::move(args)...);
        };
    }

    std::function<void()> _fn;
    std::thread _thread;
    std::shared_ptr<State> _state;
};
