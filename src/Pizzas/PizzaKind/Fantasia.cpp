//
// Created by noah on 12/05/2026.
//

#include "Fantasia.hpp"

namespace plazza::pizza::fantasia {

Fantasia::Fantasia() {
    setPizzaType(PizzaType::Fantasia);
    setPizzaSize(S);
    setPizzaCoefficient(FantasiaCoefficient);
    setPizzaIngredients({Dough, Tomato, Eggplant, Goat_cheese, Giant_love});
}

Fantasia::Fantasia(PizzaSize pizzaSize) {
    setPizzaType(PizzaType::Fantasia);
    setPizzaSize(pizzaSize);
    setPizzaCoefficient(AmericanaCoefficient);
    setPizzaIngredients({Dough, Tomato, Eggplant, Goat_cheese, Giant_love});
};
}  // namespace plazza::pizza::fantasia
