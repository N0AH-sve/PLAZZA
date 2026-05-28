#pragma once
#include <chrono>
#include <thread>
#include <vector>

#include "../Kitchens/Stock.hpp"
#include "../Pizzas/IPizza.hpp"

namespace plazza {

struct Command;

class Cook {
  public:
    Cook() = default;
    ~Cook() = default;

    void makeAPizza(const Command& cmd, float cooking_multiplier, Stock& stock);
};

}  // namespace plazza
