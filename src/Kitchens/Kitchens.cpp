#include "Kitchens.hpp"

#include "../Cooks/Cook.hpp"
#include <chrono>
#include <iostream>
#include<vector>

namespace plazza {

Kitchens::Kitchens(const std::size_t id, const std::size_t nb_cooks,
                   const std::size_t time_replace_ingredient,
                   const std::size_t cooking_time)
    : _id(id), _nbCooks(nb_cooks),
      _time_replace_ingredient(time_replace_ingredient),
      _cooking_time(cooking_time),
      _stock(time_replace_ingredient) {
    for (std::size_t i = 0; i < _nbCooks; ++i) {
        _threadsPool.emplace_back(&Kitchens::threadFunction, this);
    }
}

Kitchens::~Kitchens() {
    {
        std::unique_lock<std::mutex> lock(_mutex);
        _running = false;
    }
    _cVariable.notify_all();
    for (auto& t : _threadsPool) {
        if (t.joinable()) {
            t.join();
        }
    }
}

void Kitchens::threadFunction() {
    Cook cook;
    auto firstTimeRegistered = std::chrono::steady_clock::now();

    while (_running) {
        auto timeNow = std::chrono::steady_clock::now();
        auto timeElapsed = std::chrono::duration_cast<std::chrono::seconds>(timeNow - firstTimeRegistered);
        if (timeElapsed.count() > 5 && !_running) {
            exit(0);
        }
        Command cmd;
        {
            std::unique_lock<std::mutex> lock(_mutex);
            _cVariable.wait(lock,
                            [this] { return !_commands.empty() || !_running; });
            if (!_running && _commands.empty()) return;
            cmd = _commands.front();
            _commands.pop();
        }
        cook.makeAPizza(cmd, _cooking_time, _stock);
        --_activePizzas;
    }
}

bool Kitchens::addPizza(Command cmd) {
    std::unique_lock<std::mutex> lock(_mutex);
    if (_activePizzas >= 2 * _nbCooks) {
        return false;
    }
    _commands.push(cmd);
    ++_activePizzas;
    _cVariable.notify_one();
    return true;
}


std::size_t Kitchens::id() const {
    return _id;
}

bool Kitchens::canAccept() const { return _activePizzas < 2 * _nbCooks; }

void Kitchens::runKitchen() {
    for (auto& t : _threadsPool) {
        if (t.joinable()) {
            t.join();
        }
    }
}

std::size_t Kitchens::nb_cooks() const { return _nbCooks; }
std::size_t Kitchens::time_replace_ingredient() const {
    return _time_replace_ingredient;
}
std::size_t Kitchens::cooking_time() const { return _cooking_time; }

}  // namespace plazza
