#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <stdexcept>
#include <thread>
#include <type_traits>
#include <vector>

#include "Mutex/Mutex.hpp"

using namespace plazza;
using namespace std::chrono_literals;

namespace {
template <typename Pred>
bool waitUntil(Pred pred, const std::chrono::milliseconds timeout = 200ms) {
    const auto deadline = std::chrono::steady_clock::now() + timeout;
    while (!pred()) {
        if (std::chrono::steady_clock::now() > deadline) {
            return false;
        }
        std::this_thread::sleep_for(1ms);
    }
    return true;
}
}  // namespace

TEST(MutexTest, LockAndUnlockSucceed) {
    Mutex m;
    ASSERT_NO_THROW(m.lock());
    EXPECT_NO_THROW(m.unlock());
}

TEST(MutexTest, TryLockSucceedsWhenFree) {
    Mutex m;
    ASSERT_TRUE(m.tryLock());
    m.unlock();
}

TEST(MutexTest, TryLockFailsWhenHeldByAnotherThread) {
    Mutex m;
    std::atomic ready{false};
    std::atomic release{false};

    std::thread holder([&] {
        m.lock();
        ready = true;
        waitUntil([&] { return release.load(); });
        m.unlock();
    });

    ASSERT_TRUE(waitUntil([&] { return ready.load(); }));
    EXPECT_FALSE(m.tryLock());
    release = true;
    holder.join();
}

// NOLINTNEXTLINE(readability-function-cognitive-complexity)
TEST(MutexTest, MultipleLockUnlockCyclesSucceed) {
    Mutex m;
    for (int i = 0; i < 10; i++) {
        ASSERT_NO_THROW(m.lock());
        ASSERT_NO_THROW(m.unlock());
    }
}

TEST(MutexTest, OnlyOneThreadInsideCriticalSection) {
    Mutex m;
    std::atomic inside{0};
    std::atomic violated{false};
    constexpr int threads = 8;
    constexpr int iters = 100;

    auto worker = [&] {
        for (int i = 0; i < iters; i++) {
            m.lock();
            if (inside++ != 0) {
                violated = true;
            }
            std::this_thread::yield();
            if (inside-- != 1) {
                violated = true;
            }
            m.unlock();
        }
    };

    std::vector<std::thread> ts;
    ts.reserve(threads);
    for (int i = 0; i < threads; i++) {
        ts.emplace_back(worker);
    }
    for (auto &t : ts) {
        t.join();
    }

    EXPECT_FALSE(violated);
}

TEST(MutexTest, GetNativeWorksWithConditionVariable) {
    Mutex m;
    std::condition_variable cv;
    bool flag = false;

    std::thread producer([&] {
        m.lock();
        flag = true;
        m.unlock();
        cv.notify_one();
    });

    std::unique_lock lk(m.getNative());
    cv.wait(lk, [&] { return flag; });
    lk.unlock();

    producer.join();
    EXPECT_TRUE(flag);
}

TEST(MutexGuardTest, LockOnConstructionUnlockOnDestruction) {
    Mutex m;
    {
        const MutexGuard guard(m);
        std::atomic tried{false};
        std::atomic result{true};
        std::thread t([&] {
            result = m.tryLock();
            tried = true;
        });
        ASSERT_TRUE(waitUntil([&] { return tried.load(); }));
        EXPECT_FALSE(result);
        t.join();
    }
    EXPECT_TRUE(m.tryLock());
    m.unlock();
}

TEST(MutexGuardTest, ReleasesLockWhenExceptionUnwindsScope) {
    Mutex m;
    try {
        const MutexGuard guard(m);
        throw std::runtime_error("intentional");
    } catch (const std::exception &) {
    }
    EXPECT_TRUE(m.tryLock());
    m.unlock();
}

TEST(MutexTest, IsNonCopyableAndNonMovable) {
    static_assert(!std::is_copy_constructible_v<Mutex>);
    static_assert(!std::is_copy_assignable_v<Mutex>);
    static_assert(!std::is_move_constructible_v<Mutex>);
    static_assert(!std::is_move_assignable_v<Mutex>);
    SUCCEED();
}

TEST(MutexGuardTest, IsNonCopyableAndNonMovable) {
    static_assert(!std::is_copy_constructible_v<MutexGuard>);
    static_assert(!std::is_copy_assignable_v<MutexGuard>);
    static_assert(!std::is_move_constructible_v<MutexGuard>);
    static_assert(!std::is_move_assignable_v<MutexGuard>);
    SUCCEED();
}
