#include "Kitchens.hpp"

#include <unistd.h>

#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "../shared/exception/TimoutException.hpp"
#include "../utils/MessageQueue/MessageQueue.hpp"
#include "Cook.hpp"
#include "IPizza.hpp"

namespace plazza {

Kitchens::Kitchens(std::string name, const std::size_t nbCooks,
                   const std::size_t timeReplaceIngredient,
                   const double cookingTime)
    : _name(std::move(name)),
      _nbCooks(nbCooks),
      _timeReplaceIngredient(timeReplaceIngredient),
      _cookingTime(cookingTime) {
    for (std::size_t i = 0; i < _nbCooks; ++i) {
        _cooks.emplace_back();
    }
    _ingredients.insert({pizza::Ingredient::Dough, 5});
    _ingredients.insert({pizza::Ingredient::Tomato, 5});
    _ingredients.insert({pizza::Ingredient::Gruyere, 5});
    _ingredients.insert({pizza::Ingredient::Ham, 5});
    _ingredients.insert({pizza::Ingredient::Mushrooms, 5});
    _ingredients.insert({pizza::Ingredient::Steak, 5});
    _ingredients.insert({pizza::Ingredient::Eggplant, 5});
    _ingredients.insert({pizza::Ingredient::Goat_cheese, 5});
    _ingredients.insert({pizza::Ingredient::Giant_love, 5});
}

std::size_t Kitchens::nbCooks() const { return _nbCooks; }
std::size_t Kitchens::timeReplaceIngredient() const {
    return _timeReplaceIngredient;
}
double Kitchens::cookingTime() const { return _cookingTime; }
const std::vector<Cook>& Kitchens::cooks() const { return _cooks; }
const std::map<pizza::Ingredient, std::size_t>& Kitchens::ingredients() const {
    return _ingredients;
}
void Kitchens::run() const {
    MessageQueue queue{_name};
    MessageQueue receptionQueue(nameReceptionQueue);

    while (true) {
        PizzaPacket receive{};
        try {
            queue >> receive;
        } catch (shared::exception::TimeoutException&) {
            return;
        }
        sleep(static_cast<int>(2 * (_cookingTime / 1000)));
        receptionQueue << receive;
    }
}
}  // namespace plazza
