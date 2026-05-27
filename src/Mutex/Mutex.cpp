#include "Mutex.hpp"

#include <system_error>

#include "../shared/exception/MutexException.hpp"

using shared::exception::MutexException;

namespace plazza {

void Mutex::lock() {
    try {
        _mutex.lock();
    } catch (const std::system_error &e) {
        throw MutexException(std::string("lock() failed: ") + e.what());
    }
}

void Mutex::unlock() {
    try {
        _mutex.unlock();
    } catch (const std::system_error &e) {
        throw MutexException(std::string("unlock() failed: ") + e.what());
    }
}

bool Mutex::tryLock() {
    try {
        return _mutex.try_lock();
    } catch (const std::system_error &e) {
        throw MutexException(std::string("tryLock() failed: ") + e.what());
    }
}

std::mutex &Mutex::getNative() { return _mutex; }

MutexGuard::MutexGuard(Mutex &mutex) : _mutex(mutex) { _mutex.lock(); }

MutexGuard::~MutexGuard() noexcept {
    try {
        _mutex.unlock();
    } catch (...) {
    }
}

}  // namespace plazza
