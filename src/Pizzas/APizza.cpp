//
// Created by noah on 12/05/2026.
//

#include "APizza.hpp"

namespace plazza::pizza {

PizzaType APizza::pizzaType() { return _pizzaType; }
PizzaSize APizza::pizzaSize() { return _pizzaSize; }
PizzaCoefficient APizza::pizzaCoefficient() { return _pizzaCoefficient; }
std::vector<Ingredient> APizza::pizzaIngredient() { return _ingredients; }

void APizza::setPizzaType(PizzaType pizzaType) {_pizzaType = pizzaType; }
void APizza::setPizzaSize(PizzaSize pizzaSize) {_pizzaSize = pizzaSize; }
void APizza::setPizzaCoefficient(PizzaCoefficient pizzaCoefficient) {_pizzaCoefficient = pizzaCoefficient; }
void APizza::setPizzaIngredients(std::vector<Ingredient> ingredients) {_ingredients = ingredients; }

}  // namespace plazza::pizza
