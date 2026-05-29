#pragma once
#include "../APizza.hpp"

namespace plazza::pizza::regina {

class Regina : public APizza {
  public:
    Regina();
    explicit Regina(PizzaSize pizzaSize);
};

}  // namespace plazza::pizza::regina
