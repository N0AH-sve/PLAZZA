#include "Stock.hpp"

namespace plazza {

Stock::Stock(std::size_t ms_replace) : _ms_replace(ms_replace) {
    for (int i = pizza::Dough; i <= pizza::Giant_love; ++i) {
        _ingredients[static_cast<pizza::Ingredient>(i)] = 5;
    }
    _thread = std::thread(&Stock::thread_function, this);
}

Stock::~Stock() {
    _running = false;
    if (_thread.joinable()) {
        _thread.join();
    }
}

void Stock::thread_function() {
    while (_running) {
        std::this_thread::sleep_for(std::chrono::milliseconds(_ms_replace));
        for (auto& [ingredient, quantityy] : _ingredients) {
            quantityy += 1;
        }
    }
}

bool Stock::hasIngredients(const std::vector<pizza::Ingredient>& needed) const {
    std::map<pizza::Ingredient, std::size_t> needed_count;
    for (const auto& ing : needed) {
        needed_count[ing]++;
    }
    for (auto& [ing, quantity] : needed_count) {
        if (_ingredients.at(ing) < quantity) {
            return false;
        }
    }
    return true;
}

void Stock::consume(const std::vector<pizza::Ingredient>& needed) {
    for (auto& ing : needed) {
        _ingredients.at(ing) -= 1;
    }
}

}  // namespace plazza
