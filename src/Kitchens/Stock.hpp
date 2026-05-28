#pragma once
#include <chrono>
#include <map>
#include <mutex>
#include <thread>
#include <vector>

#include "IPizza.hpp"

namespace plazza {

class Stock {
public:
    explicit Stock(std::size_t ms_replace);
    ~Stock();

    [[nodiscard]] bool hasIngredients(const std::vector<pizza::Ingredient>& needed);
    void consume(const std::vector<pizza::Ingredient>& needed);

private:
    void thread_function();

    std::size_t _ms_replace;
    std::map<pizza::Ingredient, std::size_t> _ingredients;
    std::thread _thread;
    std::mutex _mutex;
    bool _running{true};
};

}  // namespace plazza