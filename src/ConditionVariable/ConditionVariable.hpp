#pragma once

#include <condition_variable>
#include <string>
#include <system_error>
#include <utility>

#include "Mutex/Mutex.hpp"
#include "shared/exception/ConditionVariableException.hpp"

namespace plazza {

class ConditionVariable {
  public:
    ConditionVariable() = default;
    ~ConditionVariable() = default;

    ConditionVariable(const ConditionVariable &) = delete;
    ConditionVariable &operator=(const ConditionVariable &) = delete;
    ConditionVariable(ConditionVariable &&) = delete;
    ConditionVariable &operator=(ConditionVariable &&) = delete;

    void wait(Mutex &mutex);

    template <typename Predicate>
    void wait(Mutex &mutex, Predicate pred) {
        std::unique_lock lock(mutex.getNative(), std::adopt_lock);
        try {
            _variable.wait(lock, std::move(pred));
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

    void notify();

    void notifyAll();

  private:
    std::condition_variable _variable;
};

}  // namespace plazza
