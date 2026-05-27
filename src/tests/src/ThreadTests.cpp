#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <memory>
#include <stdexcept>
#include <thread>

#include "Thread/Thread.hpp"
#include "shared/exception/ThreadException.hpp"

using shared::exception::ThreadException;

using namespace std::chrono_literals;

namespace {
template <typename Pred>
bool waitUntil(Pred pred, const std::chrono::milliseconds timeout = 500ms) {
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

TEST(ThreadTest, GetIdBeforeStartIsDefault) {
    const Thread t([] {});
    EXPECT_EQ(t.getId(), std::thread::id{});
}

TEST(ThreadTest, StartAssignsId) {
    Thread t([] {});
    t.start();
    EXPECT_NE(t.getId(), std::thread::id{});
    t.join();
}

TEST(ThreadTest, ThreadExecutesCallable) {
    std::atomic ran{false};
    Thread t([&ran] { ran = true; });
    t.start();
    t.join();
    EXPECT_TRUE(ran);
}

TEST(ThreadTest, DoubleStartThrows) {
    std::atomic block{true};
    Thread t([&block] {
        while (block) {
            std::this_thread::sleep_for(1ms);
        }
    });
    t.start();
    EXPECT_THROW(t.start(), ThreadException);
    block = false;
    t.join();
}

TEST(ThreadTest, IsRunningTrueWhileExecuting) {
    std::atomic block{true};
    Thread t([&block] {
        while (block) {
            std::this_thread::sleep_for(1ms);
        }
    });
    t.start();
    ASSERT_TRUE(waitUntil([&t] { return t.isRunning(); }));
    block = false;
    t.join();
}

TEST(ThreadTest, IsRunningFalseAfterJoin) {
    Thread t([] {});
    t.start();
    t.join();
    EXPECT_FALSE(t.isRunning());
}

TEST(ThreadTest, JoinIsIdempotent) {
    Thread t([] {});
    t.start();
    t.join();
    EXPECT_NO_THROW(t.join());
}

TEST(ThreadTest, JoinRethrowsCallableException) {
    Thread t([] { throw std::runtime_error("oops"); });
    t.start();
    EXPECT_THROW(t.join(), std::runtime_error);
}

TEST(ThreadTest, DetachAllowsIndependentExecution) {
    std::atomic ran{false};
    Thread t([&ran] {
        std::this_thread::sleep_for(5ms);
        ran = true;
    });
    t.start();
    EXPECT_NO_THROW(t.detach());
    EXPECT_TRUE(waitUntil([&ran] { return ran.load(); }));
}

TEST(ThreadTest, DetachOnNonJoinableThrows) {
    Thread t([] {});
    EXPECT_THROW(t.detach(), ThreadException);
}

TEST(ThreadTest, DetachAfterJoinThrows) {
    Thread t([] {});
    t.start();
    t.join();
    EXPECT_THROW(t.detach(), ThreadException);
}

TEST(ThreadTest, DestructorJoinsRunningThread) {
    std::atomic ran{false};
    {
        Thread t([&ran] {
            std::this_thread::sleep_for(10ms);
            ran = true;
        });
        t.start();
    }
    EXPECT_TRUE(ran);
}

TEST(ThreadTest, MoveConstructorTransfersId) {
    std::atomic block{true};
    Thread t1([&block] {
        while (block) {
            std::this_thread::sleep_for(1ms);
        }
    });
    t1.start();
    const auto id = t1.getId();
    Thread t2(std::move(t1));
    EXPECT_EQ(t1.getId(), std::thread::id{});
    EXPECT_EQ(t2.getId(), id);
    block = false;
    t2.join();
}

TEST(ThreadTest, MoveAssignmentTransfersId) {
    std::atomic block{true};
    Thread t1([&block] {
        while (block) {
            std::this_thread::sleep_for(1ms);
        }
    });
    t1.start();
    const auto id = t1.getId();
    Thread t2([] {});
    t2 = std::move(t1);
    EXPECT_EQ(t1.getId(), std::thread::id{});
    EXPECT_EQ(t2.getId(), id);
    block = false;
    t2.join();
}

TEST(ThreadTest, MoveAssignmentJoinsOldThread) {
    std::atomic ran{false};
    std::atomic block{true};
    Thread t([&] {
        while (block) {
            std::this_thread::sleep_for(1ms);
        }
        ran = true;
    });
    t.start();
    block = false;
    t = Thread([]() {});
    EXPECT_TRUE(ran);
}

TEST(ThreadTest, CallableWithArgs) {
    std::atomic<int> result{0};
    Thread t([](std::atomic<int>& out, int val) { out = val; },
             std::ref(result), 42);
    t.start();
    t.join();
    EXPECT_EQ(result.load(), 42);
}

TEST(ThreadTest, MoveOnlyCallable) {
    auto flag = std::make_unique<std::atomic<bool>>(false);
    const std::atomic<bool>* ptr = flag.get();
    Thread t([f = std::move(flag)] { *f = true; });
    t.start();
    t.join();
    EXPECT_TRUE(ptr->load());
}
