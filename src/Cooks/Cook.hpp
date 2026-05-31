#pragma once
#include <cstddef>

#include "../Pizzas/IPizza.hpp"

namespace plazza {

class Cook {
  public:
    Cook() = default;
    ~Cook() = default;

    //   void makeAPizza(pizza::PizzaCoefficient& coefficient,
    //                   pizza::Ingredient ingredient, pizza::PizzaType type,
    //                   pizza::PizzaSize size);
    //   [[nodiscard]] bool status() const;
    //
    // private:
    //   std::size_t id{};
    //   bool _busy{false};
};

}  // namespace plazza
