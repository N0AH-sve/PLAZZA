#include "Kitchens.hpp"

#include <cstddef>
#include <map>
#include <vector>

#include "../Pizzas/IPizza.hpp"

namespace plazza {

Kitchens::Kitchens(const std::size_t id, const std::size_t nbCooks,
                   const std::size_t timeReplaceIngredient,
                   const std::size_t cookingTime)
    : _id(id),
      _nbCooks(nbCooks),
      _timeReplaceIngredient(timeReplaceIngredient),
      _cookingTime(cookingTime) {
    for (int i = 0; i < _nbCooks; ++i) {
        Cook cook;
        _cooks.push_back(cook);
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

std::size_t Kitchens::id() const { return _id; }
std::size_t Kitchens::nbCooks() const { return _nbCooks; }
std::size_t Kitchens::timeReplaceIngredient() const {
    return _timeReplaceIngredient;
}
std::size_t Kitchens::cookingTime() const { return _cookingTime; }
const std::vector<Cook>& Kitchens::cooks() const { return _cooks; }
const std::map<pizza::Ingredient, std::size_t>& Kitchens::ingredients() const {
    return _ingredients;
}
}  // namespace plazza
