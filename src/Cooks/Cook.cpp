#include "Cook.hpp"

#include <cstddef>
#include <memory>
#include <sstream>
#include <string>
#include <thread>

#include "../Pizzas/IPizza.hpp"
#include "../Pizzas/PizzaFactory.hpp"
#include "../utils/Logger/Logger.hpp"

namespace plazza {

void Cook::makeAPizza(const PizzaPacket& cmd, const double cooking_multiplier,
                      Stock& stock) {
    const PizzaFactory factory;
    const std::unique_ptr<pizza::IPizza> pizza =
        factory.create(cmd.type, cmd.size);

    std::ostringstream tid;
    tid << std::this_thread::get_id();
    const std::string cookId = "cook[" + tid.str() + "]";
    const std::string pizzaDesc = std::string(pizza::pizzaTypeName(cmd.type)) +
                                  " " + pizza::pizzaSizeName(cmd.size);

    utils::Logger::getInstance().info(cookId + " starting " + pizzaDesc);

    const auto ingredients = pizza->getIngredient();
    stock.consume(ingredients);

    const auto base_time = static_cast<double>(pizza->pizzaCoefficient());
    const auto cook_time =
        static_cast<std::size_t>(base_time * 1000.0 * cooking_multiplier);
    std::this_thread::sleep_for(std::chrono::milliseconds(cook_time));

    utils::Logger::getInstance().info(cookId + " finished " + pizzaDesc);
}

}  // namespace plazza
