#pragma once

#include <mutex>

namespace plazza {

class Mutex {
  public:
    Mutex() = default;
    ~Mutex();

    Mutex(const Mutex &) = delete;
    Mutex &operator=(const Mutex &) = delete;
    Mutex(Mutex &&) = delete;
    Mutex &operator=(Mutex &&) = delete;

    void lock();

    void unlock();

    bool tryLock();

    std::mutex &getNative();

  private:
    std::mutex _mutex;
    bool _locked{false};
};

class MutexGuard {
  public:
    explicit MutexGuard(Mutex &mutex);
    ~MutexGuard();

    MutexGuard(const MutexGuard &) = delete;
    MutexGuard &operator=(const MutexGuard &) = delete;
    MutexGuard(MutexGuard &&) = delete;
    MutexGuard &operator=(MutexGuard &&) = delete;

  private:
    Mutex &_mutex;
};

}  // namespace plazza
