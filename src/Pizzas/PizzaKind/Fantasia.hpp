#pragma once

#include <vector>

#include "../APizza.hpp"

namespace plazza::pizza {

class Fantasia : public APizza {
  public:
    Fantasia();
    Fantasia(PizzaSize pizzaSize);
};

}  // namespace plazza::pizza
