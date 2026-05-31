//
// Created by noah on 12/05/2026.
//

#include "Americana.hpp"


namespace plazza::pizza::americana {

#include "../APizza.hpp"


Americana::Americana() {
    setPizzaType(PizzaType::Americana);
    setPizzaSize(S);
    setPizzaCoefficient(AmericanaCoefficient);
    setPizzaIngredients({Dough, Tomato, Gruyere, Steak});
}

Americana::Americana(const PizzaSize pizzaSize) {
    setPizzaType(PizzaType::Americana);
    setPizzaSize(pizzaSize);
    setPizzaCoefficient(AmericanaCoefficient);
    setPizzaIngredients({Dough, Tomato, Gruyere, Steak});
}
}  // namespace plazza::pizza::americana
