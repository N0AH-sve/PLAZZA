#pragma once
#include "../Kitchens/Kitchens.hpp"
#include "../Pizzas/IPizza.hpp"

namespace plazza {

class Cook : public Kitchens {
    public:
    Cook();
    ~Cook();

    void makeAPizza(pizza::PizzaCoefficient &coefficient, pizza::Ingredient ingredient, pizza::PizzaType type, pizza::PizzaSize size); // ici on fera les pizza (donc on enleve des ingredients et on cree une pizza)
    bool status(); // ici on renvoit si notre cooker est en train de cook ou non

private:
    std::size_t id;
};

}  // namespace plazza

