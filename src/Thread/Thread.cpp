#include "Thread.hpp"

#include <system_error>

#include "shared/exception/ThreadException.hpp"

using shared::exception::ThreadException;

Thread::~Thread() {
    try {
        if (_thread.joinable()) {
            if (_thread.get_id() == std::this_thread::get_id()) {
                try {
                    _thread.detach();
                } catch (...) {
                }
            } else {
                try {
                    _thread.join();
                } catch (const std::system_error &) {
                }
            }
        }
    } catch (...) {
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
    if (_thread.joinable() || (_state && _state->running.load())) {
        throw ThreadException("Thread already started");
    }

    auto newState = std::make_shared<State>();
    newState->exception = nullptr;
    _state = newState;
    try {
        _thread = std::thread([state = newState, fn = _fn] {
            state->running = true;
            try {
                fn();
            } catch (...) {
                state->exception = std::current_exception();
            }
            state->running = false;
        });
    } catch (const std::system_error &) {
        throw ThreadException("Failed to create thread");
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
