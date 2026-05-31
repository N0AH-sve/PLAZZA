#pragma once

#include <vector>

#include "IPizza.hpp"

namespace plazza::pizza {

class APizza : public IPizza {
  public:
    APizza() = default;
    ~APizza() override = default;

    [[nodiscard]] PizzaType pizzaType() override;
    [[nodiscard]] PizzaSize pizzaSize() override;
    [[nodiscard]] PizzaCoefficient pizzaCoefficient() override;
    [[nodiscard]] std::vector<Ingredient> getIngredient() override;

    void setPizzaType(PizzaType pizzaType);
    void setPizzaSize(PizzaSize pizzaSize);
    void setPizzaCoefficient(PizzaCoefficient pizzaCoefficient);
    void setPizzaIngredients(const std::vector<Ingredient> &ingredients);

  protected:
    PizzaType _pizzaType;
    PizzaSize _pizzaSize;
    PizzaCoefficient _pizzaCoefficient;
    std::vector<Ingredient> _ingredients;

  private:
};

}  // namespace plazza::pizza
