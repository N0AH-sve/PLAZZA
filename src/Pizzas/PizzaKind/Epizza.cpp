//
// Created by noah on 31/05/2026.
//

#include "Epizza.hpp"

namespace plazza::pizza::epizza {
Epizza::Epizza() {
    setPizzaType(PizzaType::Epizza);
    setPizzaSize(S);
    setPizzaCoefficient(EpizzaCoefficient);
    setPizzaIngredients({Dough, Tomato, Gruyere, Ham, Mushrooms, Eggplant,
                         Goat_cheese, Giant_love, Steak});
}

Epizza::Epizza(const PizzaSize pizzaSize) {
    setPizzaType(PizzaType::Epizza);
    setPizzaSize(pizzaSize);
    setPizzaCoefficient(EpizzaCoefficient);
    setPizzaIngredients({Dough, Tomato, Gruyere, Ham, Mushrooms, Eggplant,
                         Goat_cheese, Giant_love, Steak});
}
}  // namespace plazza::pizza::epizza
