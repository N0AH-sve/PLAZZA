#include "Kitchens.hpp"

#include "../Cooks/Cook.hpp"

namespace plazza {

Kitchens::Kitchens(const std::size_t id, const std::size_t nb_cooks,
                   const std::size_t time_replace_ingredient,
                   const std::size_t cooking_time)
    : _id(id),
      _nb_cooks(nb_cooks),
      _time_replace_ingredient(time_replace_ingredient),
      _cooking_time(cooking_time) {
    for (int i = 0; i < _nb_cooks; ++i) {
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
std::size_t Kitchens::nb_cooks() const { return _nb_cooks; }
std::size_t Kitchens::time_replace_ingredient() const { return _time_replace_ingredient; }
std::size_t Kitchens::cooking_time() const { return _cooking_time; }
const std::vector<Cook>& Kitchens::cooks() const { return _cooks; }
const std::map<pizza::Ingredient, std::size_t>& Kitchens::ingredients() const {return _ingredients; }
}  // namespace plazza
