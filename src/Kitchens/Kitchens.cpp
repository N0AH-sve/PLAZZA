#include "Kitchens.hpp"

#include <chrono>
#include <iostream>
#include <vector>

#include "../Cooks/Cook.hpp"

namespace plazza {

Kitchens::Kitchens(const std::string& name, const std::size_t nb_cooks,
                   const std::size_t time_replace_ingredient,
                   const std::size_t cooking_time)
    : _name(name),
      _stock(time_replace_ingredient),
      _messageQueueKitchen(_name),
      _nbCooks(nb_cooks),
      _time_replace_ingredient(time_replace_ingredient),
      _cooking_time(cooking_time)

{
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

    while (_running) {
        PizzaPacket cmd;
        try {
            _messageQueueKitchen >> cmd;
        } catch ([[maybe_unused]] std::exception& e) {
            return;
        }
        {
            std::unique_lock<std::mutex> lock(_mutex);
            const bool notified = _cVariable.wait_for(
                lock, std::chrono::seconds(5),
                [this] { return !_commands.empty() || !_running; });
            if (!notified && _commands.empty() && _activePizzas == 0) {
                _running = false;
                _cVariable.notify_all();
                return;
            }
            if (!_commands.empty()) {
                cmd = _commands.front();
                _commands.pop();
            } else {
                continue;
            }
        }
        cook.makeAPizza(cmd, _cooking_time, _stock);
        {
            std::unique_lock<std::mutex> lock(_mutex);
            _messageQueueKitchen << cmd;
            --_activePizzas;
        }
    }
}

bool Kitchens::addPizza(const PizzaPacket cmd) {
    std::unique_lock<std::mutex> lock(_mutex);
    if (_activePizzas >= 2 * _nbCooks) {
        return false;
    }
    _commands.push(cmd);
    ++_activePizzas;
    _cVariable.notify_one();
    return true;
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
