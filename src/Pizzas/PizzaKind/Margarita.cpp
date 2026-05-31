//
// Created by noah on 11/05/2026.
//

#include "Margarita.hpp"

namespace plazza::pizza::margarita {
Margarita::Margarita() {
    setPizzaType(PizzaType::Margarita);
    setPizzaSize(S);
    setPizzaCoefficient(MargaritaCoefficient);
    setPizzaIngredients({Dough, Tomato, Gruyere});
}

Margarita::Margarita(const PizzaSize pizzaSize) {
    setPizzaType(PizzaType::Margarita);
    setPizzaSize(pizzaSize);
    setPizzaCoefficient(MargaritaCoefficient);
    setPizzaIngredients({Dough, Tomato, Gruyere});
}
}  // namespace plazza::pizza::margarita
