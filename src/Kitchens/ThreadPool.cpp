#include "ThreadPool.hpp"

#include <cstddef>

namespace plazza {

ThreadPool::ThreadPool(const std::size_t nbThreads) : _nbThreads(nbThreads) {}

}  // namespace plazza
