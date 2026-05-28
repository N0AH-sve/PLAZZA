#pragma once
#include "../Kitchens/Kitchens.hpp"
#include "../Pizzas/IPizza.hpp"

namespace plazza {

class Cook {
  public:
    Cook() = default;
    ~Cook() = default;

    void makeAPizza(pizza::PizzaCoefficient &coefficient,
                    pizza::Ingredient ingredient, pizza::PizzaType type,
                    pizza::PizzaSize size, std::size_t time);
    // bool status();
};

}  // namespace plazza
