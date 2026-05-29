//
// Created by noah on 12/05/2026.
//

#include "APizza.hpp"

namespace plazza::pizza {

PizzaType APizza::pizzaType() { return _pizzaType; }
PizzaSize APizza::pizzaSize() { return _pizzaSize; }
PizzaCoefficient APizza::pizzaCoefficient() { return _pizzaCoefficient; }
std::vector<Ingredient> APizza::getIngredient() { return _ingredients; }

void APizza::setPizzaType(const PizzaType pizzaType) { _pizzaType = pizzaType; }
void APizza::setPizzaSize(const PizzaSize pizzaSize) { _pizzaSize = pizzaSize; }
void APizza::setPizzaCoefficient(const PizzaCoefficient pizzaCoefficient) {
    _pizzaCoefficient = pizzaCoefficient;
}
void APizza::setPizzaIngredients(const std::vector<Ingredient> &ingredients) {
    _ingredients = ingredients;
}

}  // namespace plazza::pizza
