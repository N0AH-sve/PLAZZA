#pragma once

#include <vector>

namespace plazza::pizza {

enum PizzaType {  = 1, Margarita = 2, Americana = 4, Fantasia = 8 };
enum PizzaSize { S = 1, M = 2, L = 4, XL = 8, XXL = 16 };
enum Ingredient {
    Dough,
    Tomato,
    Gruyere,
    Ham,
    Mushrooms,
    Steak,
    Eggplant,
    Goat_cheese,
    Giant_love
};

enum PizzaCoefficient {
    ReginaCoefficient = 1,
    MargaritaCoefficient = 2,
    AmericanaCoefficient = 2,
    FantasiaCoefficient = 4,
};

class IPizza {
  public:
    IPizza() = default;
    virtual ~IPizza() = default;

    std::vector<Ingredient> getIngredient() const;

  protected:
    PizzaType _pizzaType;
    PizzaSize _pizzaSize;
    PizzaCoefficient _pizzaCoefficient;
    std::vector<Ingredient> _ingredients;
};
}  // namespace plazza::pizza
