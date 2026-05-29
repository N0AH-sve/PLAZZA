#pragma once
#include <vector>

#include "../APizza.hpp"

namespace plazza::pizza::margarita {

class Margarita : public APizza {
  public:
    Margarita();
    explicit Margarita(PizzaSize pizzaSize);
};

}  // namespace plazza::pizza::margarita
