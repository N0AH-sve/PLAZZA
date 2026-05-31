#pragma once

#include <vector>

#include "../APizza.hpp"

namespace plazza::pizza::americana {

class Americana : public APizza {
  public:
    Americana();
    explicit Americana(PizzaSize pizzaSize);
};

}  // namespace plazza::pizza::americana
