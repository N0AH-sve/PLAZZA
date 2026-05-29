#pragma once
#include <cstddef>
#include <map>
#include <string>
#include <vector>

#include "../Cooks/Cook.hpp"
#include "../Pizzas/IPizza.hpp"

namespace plazza {

static constexpr std::string nameReceptionQueue = "/reception";

class Kitchens {
  public:
    Kitchens(std::string name, std::size_t nbCooks,
             std::size_t timeReplaceIngredient, double cookingTime);
    ~Kitchens() = default;

    [[nodiscard]] std::size_t nbCooks() const;
    [[nodiscard]] std::size_t timeReplaceIngredient() const;
    [[nodiscard]] double cookingTime() const;
    [[nodiscard]] const std::vector<Cook>& cooks() const;
    [[nodiscard]] const std::map<pizza::Ingredient, std::size_t>& ingredients()
        const;

    void updateIngredients(
        std::map<pizza::Ingredient, std::size_t>&
            ingredients);  // fonction qui est appelé par un cook, et qui lui
                           // permettra d'enlever tant d'ingrédients .
    void putToWork();      // parser les cooks et en déclencher un
    // TODO : rajouter une fonction qui nous permettra d'éxécuter styatus (pour
    // que la réception fasse son choix de kitchen), et penser a y rajouter le
    // log dans ce status, comme la reception n'appelle qu'une seule et unique
    // fct
    void run() const;

  private:
    std::string _name;
    std::size_t _nbCooks;
    std::size_t _timeReplaceIngredient;
    double _cookingTime;
    std::vector<Cook> _cooks;
    std::map<pizza::Ingredient, std::size_t> _ingredients{};
    std::size_t workingTime{0};
};

}  // namespace plazza
