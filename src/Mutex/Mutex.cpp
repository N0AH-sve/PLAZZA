#include "Mutex.hpp"

#include <iostream>

#include "../shared/exception/MutexException.hpp"

using shared::exception::MutexException;

namespace plazza {

Mutex::~Mutex() {
    if (_locked) {
        std::cerr << "Mutex: mutex destroyed while still locked";
        try {
            _mutex.unlock();
        } catch (...) {
        }
    }
}

void Mutex::lock() {
    try {
        _mutex.lock();
        _locked = true;
    } catch (const std::system_error &e) {
        throw MutexException(std::string("lock() failed: ") + e.what());
    }
}

void Mutex::unlock() {
    try {
        _mutex.unlock();
        _locked = false;
    } catch (const std::system_error &e) {
        throw MutexException(std::string("unlock() failed: ") + e.what());
    }
}

bool Mutex::tryLock() {
    const bool acquired = _mutex.try_lock();
    if (acquired) {
        _locked = true;
    }
    return acquired;
}

std::mutex &Mutex::getNative() { return _mutex; }

MutexGuard::MutexGuard(Mutex &mutex) : _mutex(mutex) { _mutex.lock(); }

MutexGuard::~MutexGuard() { _mutex.unlock(); }

}  // namespace plazza
