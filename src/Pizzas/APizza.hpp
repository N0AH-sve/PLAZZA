#pragma once

#include <vector>

#include "IPizza.hpp"

namespace plazza::pizza {

class APizza : public IPizza {
  public:
    [[nodiscard]] PizzaType pizzaType();
    [[nodiscard]] PizzaSize pizzaSize();
    [[nodiscard]] PizzaCoefficient pizzaCoefficient();
    [[nodiscard]] std::vector<Ingredient> pizzaIngredient();

    void setPizzaType(PizzaType pizzaType);
    void setPizzaSize(PizzaSize pizzaSize);
    void setPizzaCoefficient(PizzaCoefficient pizzaCoefficient);
    void setPizzaIngredients(std::vector<Ingredient> ingredients);

  private:
};

}  // namespace plazza::pizza
