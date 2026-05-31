#include "PizzaFactory.hpp"

#include "PizzaKind/Americana.hpp"
#include "PizzaKind/Fantasia.hpp"
#include "PizzaKind/Margarita.hpp"
#include "PizzaKind/Regina.hpp"

namespace plazza {

PizzaFactory::PizzaFactory() {
    _creators[pizza::Regina] =
        [](pizza::PizzaSize size) -> std::unique_ptr<pizza::IPizza> {
        return std::make_unique<::plazza::pizza::regina::Regina>(size);
    };
    _creators[pizza::Americana] =
        [](pizza::PizzaSize size) -> std::unique_ptr<pizza::IPizza> {
        return std::make_unique<::plazza::pizza::americana::Americana>(size);
    };
    _creators[pizza::Fantasia] =
        [](pizza::PizzaSize size) -> std::unique_ptr<pizza::IPizza> {
        return std::make_unique<::plazza::pizza::fantasia::Fantasia>(size);
    };
    _creators[pizza::Margarita] =
        [](pizza::PizzaSize size) -> std::unique_ptr<pizza::IPizza> {
        return std::make_unique<::plazza::pizza::margarita::Margarita>(size);
    };
}

std::unique_ptr<pizza::IPizza> PizzaFactory::create(
    const pizza::PizzaType name, const pizza::PizzaSize size) const {
    if (const auto it = _creators.find((name));
        it != _creators.end()) {
        return it->second(size);
    }
    return nullptr;
}

}  // namespace plazza
