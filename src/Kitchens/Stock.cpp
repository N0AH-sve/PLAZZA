#include "Stock.hpp"

#include <cstddef>
#include <string>
#include <utility>

#include "../utils/Logger/Logger.hpp"
#include "IPizza.hpp"

namespace plazza {

Stock::Stock(std::size_t ms_replace, std::string name)
    : _ms_replace(ms_replace), _name(std::move(name)) {
    for (int i = pizza::Dough; i <= pizza::Giant_love; ++i) {
        _ingredients[static_cast<pizza::Ingredient>(i)] = 5;
    }
    _thread = std::thread(&Stock::thread_function, this);
}

Stock::~Stock() {
    {
        std::scoped_lock lock(_mutex);
        _running = false;
    }
    if (_thread.joinable()) {
        _thread.join();
    }
}

void Stock::thread_function() {
    while (true) {
        std::this_thread::sleep_for(std::chrono::milliseconds(_ms_replace));
        std::scoped_lock const lock(_mutex);
        if (!_running) {
            return;
        }
        for (auto& [ingredient, qty] : _ingredients) {
            qty += 1;
        }
        utils::Logger::getInstance().info(_name + " ingredients restocked");
    }
}

bool Stock::hasIngredients(const std::vector<pizza::Ingredient>& needed) const {
    std::map<pizza::Ingredient, std::size_t> needed_count;
    for (const auto& ing : needed) {
        needed_count[ing]++;
    }
    for (const auto& [ing, qty] : needed_count) {
        if (_ingredients.at(ing) < qty) {
            return false;
        }
    }
    return true;
}

void Stock::consume(const std::vector<pizza::Ingredient>& needed) {
    std::unique_lock lock(_mutex);
    while (!hasIngredients(needed)) {
        lock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        lock.lock();
    }
    for (const auto& ing : needed) {
        _ingredients.at(ing) -= 1;
    }
}

std::map<pizza::Ingredient, std::size_t> Stock::getIngredients() {
    std::scoped_lock const lock(_mutex);
    return _ingredients;
}

}  // namespace plazza
