//
// Created by noah on 12/05/2026.
//

#include "Regina.hpp"

namespace plazza::pizza {

Regina::Regina() {
    setPizzaType(PizzaType::Regina);
    setPizzaSize(S);
    setPizzaCoefficient(ReginaCoefficient);
    setPizzaIngredients({Dough, Tomato, Gruyere, Ham,
                                           Mushrooms});
}

Regina::Regina(const PizzaSize pizzaSize) {
    setPizzaType(PizzaType::Regina);
    setPizzaSize(pizzaSize);
    setPizzaCoefficient(ReginaCoefficient);
    setPizzaIngredients({Dough, Tomato, Gruyere, Ham,
                                           Mushrooms});
};

}  // namespace plazza::pizza
