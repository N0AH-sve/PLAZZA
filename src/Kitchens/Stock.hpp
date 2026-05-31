#pragma once
#include <cstddef>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "IPizza.hpp"

namespace plazza {

class Stock {
  public:
    Stock(std::size_t ms_replace, std::string name);
    ~Stock();
    void consume(const std::vector<pizza::Ingredient>& needed);
    [[nodiscard]] std::map<pizza::Ingredient, std::size_t> getIngredients();

  private:
    void thread_function();

    bool hasIngredients(const std::vector<pizza::Ingredient>& needed) const;

    std::size_t _ms_replace;
    std::string _name;
    std::map<pizza::Ingredient, std::size_t> _ingredients;
    std::thread _thread;
    std::mutex _mutex;
    bool _running{true};
};

}  // namespace plazza
