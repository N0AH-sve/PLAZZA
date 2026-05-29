#include "Cook.hpp"

#include <iostream>
#include <thread>

#include "../Kitchens/Kitchens.hpp"
#include "APizza.hpp"
#include "PizzaFactory.hpp"

namespace plazza {

void Cook::makeAPizza(const PizzaPacket& cmd, const float cooking_multiplier,
                      Stock& stock) {
    const PizzaFactory factory;
    const std::unique_ptr<pizza::IPizza> pizza = factory.create(
        std::to_string(cmd.type), static_cast<pizza::PizzaSize>(cmd.size));
    const auto ingredients = pizza->getIngredient();
    while (!stock.hasIngredients(ingredients)) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    stock.consume(ingredients);

    const float base_time = static_cast<float>(pizza->pizzaCoefficient());
    const auto cook_time =
        static_cast<std::size_t>(base_time * 1000.0f * cooking_multiplier);
    std::this_thread::sleep_for(std::chrono::milliseconds(cook_time));
}

}  // namespace plazza
