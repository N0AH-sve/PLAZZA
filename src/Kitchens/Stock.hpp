#pragma once
#include <chrono>
#include <map>
#include <thread>
#include "IPizza.hpp"

namespace plazza {

class Stock {
public:
    explicit Stock(std::size_t ms_replace);
    ~Stock();

    [[nodiscard]] bool hasIngredients(const std::vector<pizza::Ingredient>& needed) const;
    void consume(const std::vector<pizza::Ingredient>& needed);

private:
    void thread_function();

    std::size_t _ms_replace;
    std::map<pizza::Ingredient, std::size_t> _ingredients;
    std::thread _thread;
    bool _running{true};
};

}  // namespace plazza