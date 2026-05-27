#pragma once

#include <condition_variable>
#include <utility>

#include "Mutex/Mutex.hpp"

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
        _variable.wait(lock, std::move(pred));
        lock.release();
    }

    void notify();

    void notifyAll();

  private:
    std::condition_variable _variable;
};

}  // namespace plazza
