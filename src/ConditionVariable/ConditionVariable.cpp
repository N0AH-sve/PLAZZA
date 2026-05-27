#include "ConditionVariable/ConditionVariable.hpp"

namespace plazza {

void ConditionVariable::wait(Mutex &mutex) {
    std::unique_lock lock(mutex.getNative(), std::adopt_lock);
    _variable.wait(lock);
    lock.release();
}

void ConditionVariable::notify() { _variable.notify_one(); }

void ConditionVariable::notifyAll() { _variable.notify_all(); }

}  // namespace plazza
