#include <gtest/gtest.h>

#include <thread>

#include "ConditionVariable/ConditionVariable.hpp"
#include "Mutex/Mutex.hpp"

using namespace plazza;

TEST(ConditionVariableTest, WaitAndNotifyWorkWithMutexWrapper) {
    Mutex m;
    ConditionVariable cv;
    bool ready = false;

    std::thread worker([&] {
        const MutexGuard guard(m);
        cv.wait(m, [&] { return ready; });
    });

    {
        const MutexGuard guard(m);
        ready = true;
    }
    cv.notifyAll();

    worker.join();
    SUCCEED();
}

