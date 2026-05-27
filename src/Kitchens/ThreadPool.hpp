#pragma once
#include <cstddef>

namespace plazza {

class ThreadPool {
  public:
    explicit ThreadPool(std::size_t nbThreads);
    ~ThreadPool() = default;

  private:
    std::size_t _nbThreads;
};

}  // namespace plazza
