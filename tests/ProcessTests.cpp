#include <gtest/gtest.h>
#include <sys/wait.h>
#include <unistd.h>

#include <csignal>
#include <stdexcept>

#include "Process/Process.hpp"
#include "exceptions/ProcessException.hpp"

static std::pair<int, int> makePipe() {
    int fds[2];
    if (pipe(fds) != 0) {
        throw std::runtime_error("pipe() failed");
    }
    return {fds[0], fds[1]};
}

TEST(ProcessTest, GetPidBeforeStartIsNegative) {
    const Process p([] {});
    EXPECT_EQ(p.getPid(), -1);
}

TEST(ProcessTest, StartAssignsValidPid) {
    Process p([] {});
    p.start();
    EXPECT_GT(p.getPid(), 0);
    p.wait();
}

TEST(ProcessTest, ChildExecutesCallable) {
    auto [rfd, wfd] = makePipe();
    Process p([wfd] {
        constexpr char c = 'x';
        write(wfd, &c, 1);
    });
    p.start();
    close(wfd);
    char buf{};
    EXPECT_EQ(read(rfd, &buf, 1), 1);
    close(rfd);
    EXPECT_EQ(buf, 'x');
    p.wait();
}

TEST(ProcessTest, DoubleStartThrows) {
    Process p([] {});
    p.start();
    EXPECT_THROW(p.start(), ProcessException);
    p.wait();
}

TEST(ProcessTest, IsRunningTrueWhileChildAlive) {
    auto [rfd, wfd] = makePipe();
    Process p([rfd]() {
        char buf{};
        read(rfd, &buf, 1);
    });
    p.start();
    close(rfd);
    EXPECT_TRUE(p.isRunning());
    write(wfd, "x", 1);
    close(wfd);
    p.wait();
}

TEST(ProcessTest, IsRunningFalseAfterWait) {
    Process p([] {});
    p.start();
    p.wait();
    EXPECT_FALSE(p.isRunning());
}

TEST(ProcessTest, WaitIsIdempotent) {
    Process p([] {});
    p.start();
    p.wait();
    EXPECT_NO_THROW(p.wait());
}

TEST(ProcessTest, KillTerminatesRunningChild) {
    auto [rfd, wfd] = makePipe();
    Process p([rfd] {
        char buf{};
        read(rfd, &buf, 1);
    });
    p.start();
    close(rfd);
    close(wfd);
    ASSERT_TRUE(p.isRunning());
    p.kill(SIGTERM);
    p.wait();
    EXPECT_FALSE(p.isRunning());
}

TEST(ProcessTest, KillBeforeStartThrows) {
    const Process p([] {});
    EXPECT_THROW(p.kill(), ProcessException);
}

TEST(ProcessTest, KillAfterWaitThrows) {
    Process p([] {});
    p.start();
    p.wait();
    EXPECT_THROW(p.kill(), ProcessException);
}

TEST(ProcessTest, DestructorReapsChild) {
    pid_t pid{};
    {
        Process p([] {});
        p.start();
        pid = p.getPid();
    }
    int status{};
    EXPECT_EQ(waitpid(pid, &status, WNOHANG), -1);
    EXPECT_EQ(errno, ECHILD);
}

TEST(ProcessTest, ThrowingCallableExitsCleanly) {
    Process p([] { throw std::runtime_error("intentional"); });
    p.start();
    p.wait();
    EXPECT_FALSE(p.isRunning());
}

TEST(ProcessTest, MoveConstructorTransfersPid) {
    Process p1([] {});
    p1.start();
    const pid_t pid = p1.getPid();
    Process p2(std::move(p1));
    EXPECT_EQ(p1.getPid(), -1);
    EXPECT_EQ(p2.getPid(), pid);
    p2.wait();
}

TEST(ProcessTest, MoveAssignmentTransfersPid) {
    Process p1([] {});
    p1.start();
    const pid_t pid = p1.getPid();
    Process p2([] {});
    p2 = std::move(p1);
    EXPECT_EQ(p1.getPid(), -1);
    EXPECT_EQ(p2.getPid(), pid);
    p2.wait();
}

TEST(ProcessTest, MoveAssignmentReapsOldChild) {
    auto [rfd, wfd] = makePipe();
    Process p([rfd] {
        char buf{};
        read(rfd, &buf, 1);
    });
    p.start();
    close(rfd);
    const pid_t old_pid = p.getPid();

    close(wfd);

    int status{};
    EXPECT_EQ(waitpid(old_pid, &status, WNOHANG), -1);
    EXPECT_EQ(errno, ECHILD);
}
