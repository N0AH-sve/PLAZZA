#include "Thread.hpp"

#include <system_error>

#include "exceptions/ThreadException.hpp"

Thread::Thread(std::function<void()> fn)
    : _fn(std::move(fn)), _state(std::make_shared<State>()) {}

Thread::~Thread() noexcept {
    if (_thread.joinable()) {
        _thread.join();
    }
}

Thread::Thread(Thread &&other) noexcept
    : _fn(std::move(other._fn)),
      _thread(std::move(other._thread)),
      _state(std::move(other._state)) {
    other._state = std::make_shared<State>();
}

Thread &Thread::operator=(Thread &&other) noexcept {
    if (this != &other) {
        if (_thread.joinable()) {
            _thread.join();
        }
        _fn = std::move(other._fn);
        _thread = std::move(other._thread);
        _state = std::move(other._state);
        other._state = std::make_shared<State>();
    }
    return *this;
}

void Thread::start() {
    if (_thread.joinable()) {
        throw ThreadException("Thread already started");
    }
    _state->exception = nullptr;
    auto state = _state;
    try {
        _thread = std::thread([state, fn = _fn]() {
            state->running = true;
            try {
                fn();
            } catch (...) {
                state->exception = std::current_exception();
            }
            state->running = false;
        });
    } catch (const std::system_error &e) {
        throw ThreadException("Failed to create thread", e.code().value());
    }
}

void Thread::join() {
    if (!_thread.joinable()) {
        return;
    }
    _thread.join();
    if (_state->exception) {
        std::rethrow_exception(_state->exception);
    }
}

void Thread::detach() {
    if (!_thread.joinable()) {
        throw ThreadException("Cannot detach: thread is not joinable");
    }
    _thread.detach();
}

bool Thread::isRunning() const { return _state && _state->running.load(); }

std::thread::id Thread::getId() const { return _thread.get_id(); }
