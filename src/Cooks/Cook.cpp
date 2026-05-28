#include "Cook.hpp"

#include <iostream>
#include <thread>

#include "../Kitchens/Kitchens.hpp"  // pour Command, ici seulement dans le .cpp

namespace plazza {


void Cook::makeAPizza(const Command& cmd, float cooking_multiplier,
                      Stock& stock) {
    // auto [ingredients, base_time] = PizzaFactory(cmd.type);
    while (!stock.hasIngredients(ingredients)) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    stock.consume(ingredients);
    auto cook_time =
        static_cast<std::size_t>(base_time * 1000 * cooking_multiplier);
    std::this_thread::sleep_for(std::chrono::milliseconds(cook_time));

    std::cout << "[Cook] Pizza prête : type=" << cmd.type
              << " size=" << cmd.size << std::endl;
}

}  // namespace plazza
