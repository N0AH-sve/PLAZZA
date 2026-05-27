#pragma once
#include <cstddef>
#include <thread>
#include <vector>

namespace plazza {

class ThreadPool {
  public:
    explicit ThreadPool(std::size_t nbThreads);
    ~ThreadPool() = default;

  private:
    std::size_t _nbThreads;
    // std::vector<TASKS> _tasks;
};

}  // namespace plazza
