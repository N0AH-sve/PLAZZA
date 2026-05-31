#include "Process.hpp"

#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <functional>
#include <utility>

#include "../shared/exception/ProcessException.hpp"

using shared::exception::ProcessException;

Process::Process(std::function<void()> fn) : _fn(std::move(fn)) {}

Process::~Process() noexcept { _terminate(); }

Process::Process(Process&& other) noexcept
    : _fn(std::move(other._fn)),
      _pid(other._pid),
      _started(other._started),
      _reaped(other._reaped) {
    other._pid = -1;
    other._started = false;
    other._reaped = true;
}

Process& Process::operator=(Process&& other) noexcept {
    if (this != &other) {
        _terminate();
        _fn = std::move(other._fn);
        _pid = other._pid;
        _started = other._started;
        _reaped = other._reaped;
        other._pid = -1;
        other._started = false;
        other._reaped = true;
    }
    return *this;
}

void Process::start() {
    if (_started) {
        throw ProcessException("Process already started");
    }

    const pid_t pid = fork();
    if (pid < 0) {
        throw ProcessException("fork() failed");
    }

    if (pid == 0) {
        try {
            _fn();
        } catch (...) {
            _exit(1);
        }
        _exit(0);
    }

    _pid = pid;
    _started = true;
}

void Process::wait() {
    if (!_started || _reaped) {
        return;
    }
    int status{};
    pid_t result{};
    while (true) {
        result = waitpid(_pid, &status, 0);
        if (result != -1 || errno != EINTR) {
            break;
        }
    }
    if (result == _pid || (result == -1 && errno == ECHILD)) {
        _reaped = true;
    }
}

bool Process::isRunning() {
    if (!_started || _reaped) {
        return false;
    }
    _reapIfDone();
    return !_reaped;
}

pid_t Process::getPid() const { return _pid; }

void Process::kill(const int signal) const {
    if (!_started || _reaped) {
        throw ProcessException("Cannot send signal: process is not running");
    }
    if (::kill(_pid, signal) != 0) {
        throw ProcessException("kill() failed");
    }
}

void Process::_reapIfDone() {
    int status{};
    if (const pid_t result = waitpid(_pid, &status, WNOHANG);
        result == _pid || (result == -1 && errno == ECHILD)) {
        _reaped = true;
    }
}

void Process::_terminate() {
    if (!_started || _reaped) {
        return;
    }
    int status{};
    if (const pid_t probe = waitpid(_pid, &status, WNOHANG); probe == 0) {
        ::kill(_pid, SIGTERM);
        pid_t result{};
        while (true) {
            result = waitpid(_pid, &status, 0);
            if (result != -1 || errno != EINTR) {
                break;
            }
        }
    }
    _reaped = true;
}
