#pragma once
#include <chrono>
#include <thread>
#include <vector>

#include "../Kitchens/Stock.hpp"
#include "../Pizzas/IPizza.hpp"
#include "../utils/MessageQueue/MessageQueue.hpp"

namespace plazza {

class Cook {
  public:
    Cook() = default;
    ~Cook() = default;

    void makeAPizza(const PizzaPacket& cmd, double cooking_multiplier,
                    Stock& stock);
};

}  // namespace plazza
