#pragma once
#include "../APizza.hpp"

namespace plazza::pizza {

class Regina : public APizza {
  public:
    Regina();
    explicit Regina(PizzaSize pizzaSize);
};

}  // namespace plazza::pizza
