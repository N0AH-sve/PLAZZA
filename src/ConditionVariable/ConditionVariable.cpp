#include "ConditionVariable/ConditionVariable.hpp"

#include <system_error>

#include "shared/exception/ConditionVariableException.hpp"

namespace plazza {

void ConditionVariable::wait(Mutex &mutex) {
    std::unique_lock lock(mutex.getNative(), std::adopt_lock);
    try {
        _variable.wait(lock);
    } catch (const std::system_error &e) {
        lock.release();
        throw shared::exception::ConditionVariableException(
            std::string("wait() failed: ") + e.what());
    } catch (...) {
        lock.release();
        throw;
    }
    lock.release();
}

void ConditionVariable::notify() { _variable.notify_one(); }

void ConditionVariable::notifyAll() { _variable.notify_all(); }

}  // namespace plazza
