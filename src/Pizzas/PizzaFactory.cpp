#include "PizzaFactory.hpp"

#include "PizzaKind/Americana.hpp"
#include "PizzaKind/Fantasia.hpp"
#include "PizzaKind/Margarita.hpp"
#include "PizzaKind/Regina.hpp"

namespace plazza {

PizzaFactory::PizzaFactory() {
    _creators["Regina"] =
        [](pizza::PizzaSize size) -> std::unique_ptr<pizza::IPizza> {
        return std::make_unique<::plazza::pizza::regina::Regina>(size);
    };
    _creators["Americana"] =
        [](pizza::PizzaSize size) -> std::unique_ptr<pizza::IPizza> {
        return std::make_unique<::plazza::pizza::americana::Americana>(size);
    };
    _creators["Fantasia"] =
        [](pizza::PizzaSize size) -> std::unique_ptr<pizza::IPizza> {
        return std::make_unique<::plazza::pizza::fantasia::Fantasia>(size);
    };
    _creators["Margarita"] =
        [](pizza::PizzaSize size) -> std::unique_ptr<pizza::IPizza> {
        return std::make_unique<::plazza::pizza::margarita::Margarita>(size);
    };
}

std::unique_ptr<pizza::IPizza> PizzaFactory::create(
    const std::string_view name, const pizza::PizzaSize size) const {
    if (const auto it = _creators.find(std::string(name));
        it != _creators.end()) {
        return it->second(size);
    }
    return nullptr;
}

}  // namespace plazza
