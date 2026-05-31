#pragma once

#include <cstddef>
#include <vector>

namespace plazza::pizza {
enum PizzaType {
    Regina = 1,
    Margarita = 2,
    Americana = 4,
    Fantasia = 8,
    Epizza = 42
};
static constexpr std::size_t INGREDIENT_COUNT = 9;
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
    EpizzaCoefficient = 1,
};

inline const char* pizzaTypeName(const PizzaType t) {
    switch (t) {
        case Regina:
            return "Regina";
        case Margarita:
            return "Margarita";
        case Americana:
            return "Americana";
        case Fantasia:
            return "Fantasia";
        case Epizza:
            return "Epizza";
    }
    return "?";
}

inline const char* pizzaSizeName(const PizzaSize s) {
    switch (s) {
        case S:
            return "S";
        case M:
            return "M";
        case L:
            return "L";
        case XL:
            return "XL";
        case XXL:
            return "XXL";
    }
    return "?";
}

class IPizza {
  public:
    IPizza() = default;
    virtual ~IPizza() = default;

    virtual std::vector<Ingredient> getIngredient() = 0;
    virtual PizzaType pizzaType() = 0;
    virtual PizzaSize pizzaSize() = 0;
    virtual PizzaCoefficient pizzaCoefficient() = 0;
};

}  // namespace plazza::pizza
