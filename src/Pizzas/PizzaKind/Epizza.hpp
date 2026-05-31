#include "APizza.hpp"
namespace plazza::pizza::epizza {

class Epizza : public APizza {
  public:
    Epizza();
    explicit Epizza(PizzaSize pizzaSize);
};

}  // namespace plazza::pizza::epizza
