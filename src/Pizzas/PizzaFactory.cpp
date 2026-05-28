
#include "PizzaFactory.hpp"

#include "Regina.hpp"
#include "Americana.hpp"
#include "Fantasia.hpp"
#include "Margarita.hpp"

namespace plazza {
PizzaFactory::PizzaFactory() {
    _creators["Regina"] = []() -> std::unique_ptr<pizza::IPizza> {
        return std::make_unique<pizza::APizza>(pizza::Regina);
    };
    _creators["Americana"] = []() -> std::unique_ptr<pizza::IPizza> {
        return std::make_unique<pizza::APizza>(pizza::Americana);
    };
    _creators["Fantasia"] = []() -> std::unique_ptr<pizza::IPizza> {
        return std::make_unique<pizza::APizza>(pizza::Fantasia);
    };
    _creators["Margarita"] = []() -> std::unique_ptr<pizza::IPizza> {
        return std::make_unique<pizza::APizza>(pizza::Margarita);
    };

}
}  // namespace plazza
