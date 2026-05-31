#include "Kitchens.hpp"

#include <chrono>
#include <string>
#include <vector>

#include "../Cooks/Cook.hpp"
#include "../Pizzas/IPizza.hpp"
#include "../shared/exception/TimoutException.hpp"
#include "../utils/Logger/Logger.hpp"

namespace plazza {

Kitchens::Kitchens(const std::string& name, const std::size_t nb_cooks,
                   const std::size_t time_replace_ingredient,
                   const double cooking_time)
    : _name(name),
      _kitchenId(std::stoull(name.substr(name.rfind('_') + 1))),
      _stock(time_replace_ingredient, name),
      _messageQueueKitchen(_name),
      _statusReqQueue(_name + "_sreq"),
      _nbCooks(nb_cooks),
      _time_replace_ingredient(time_replace_ingredient),
      _cooking_time(cooking_time),
      _lastActiveTime(std::chrono::steady_clock::now()) {
    const std::string logName = "logs/plazza_" + name.substr(1) + ".log";
    utils::Logger::getInstance().setLogFile(logName);
}

Kitchens::~Kitchens() {
    {
        std::unique_lock<std::mutex> const lock(_mutex);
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
        {
            std::unique_lock<std::mutex> lock(_mutex);
            _cVariable.wait(lock,
                            [this] { return !_commands.empty() || !_running; });
            if (!_running && _commands.empty()) {
                break;
            }
            cmd = _commands.front();
            _commands.pop();
            _isInactive = false;
        }
        cook.makeAPizza(cmd, _cooking_time, _stock);
        {
            std::unique_lock<std::mutex> const lock(_mutex);
            _receptionQueue << cmd;
            --_activePizzas;
            if (_activePizzas == 0 && _commands.empty()) {
                _lastActiveTime = std::chrono::steady_clock::now();
                _isInactive = true;
                utils::Logger::getInstance().info(
                    _name + " idle, will close in 5s if no new orders");
            }
        }
    }
}

bool Kitchens::addPizza(const PizzaPacket cmd) {
    std::unique_lock<std::mutex> const lock(_mutex);
    if (!canAccept()) {
        utils::Logger::getInstance().warning(
            _name + " at capacity, refusing " + pizza::pizzaTypeName(cmd.type) +
            " " + pizza::pizzaSizeName(cmd.size));
        return false;
    }
    _commands.push(cmd);
    ++_activePizzas;
    _isInactive = false;
    _cVariable.notify_one();
    return true;
}

bool Kitchens::canAccept() const { return _activePizzas < 2 * _nbCooks; }

void Kitchens::sendStatus() {
    const StatusPacket packet = buildStatusPacket();
    _statusRespQueue << packet;
}

StatusPacket Kitchens::buildStatusPacket() {
    StatusPacket packet{};
    packet.kitchenId = _kitchenId;
    packet.nbCooks = _nbCooks;
    {
        std::unique_lock const lock(_mutex);
        packet.activePizzas = _activePizzas;
        packet.queuedPizzas = _commands.size();
    }
    const auto ingredients = _stock.getIngredients();
    for (std::size_t i = 0; i < pizza::INGREDIENT_COUNT; ++i) {
        packet.ingredients[i] =
            ingredients.at(static_cast<pizza::Ingredient>(i));
    }
    return packet;
}

void Kitchens::runKitchen() {
    for (std::size_t i = 0; i < _nbCooks; ++i) {
        _threadsPool.emplace_back([this] { threadFunction(); });
    }

    while (_running) {
        try {
            PizzaPacket cmd{};
            _messageQueueKitchen >> cmd;
            if (addPizza(cmd)) {
                utils::Logger::getInstance().info(
                    _name + " received " + pizza::pizzaTypeName(cmd.type) +
                    " " + pizza::pizzaSizeName(cmd.size));
            }
        } catch (const shared::exception::TimeoutException&) {
            {
                std::unique_lock<std::mutex> const lock(_mutex);
                if (_isInactive) {
                    const auto now = std::chrono::steady_clock::now();
                    const auto elapsed =
                        std::chrono::duration_cast<std::chrono::seconds>(
                            now - _lastActiveTime)
                            .count();
                    if (elapsed >= 5) {
                        utils::Logger::getInstance().info(_name + " closing");
                        _running = false;
                        break;
                    }
                }
            }
        } catch (...) {
            break;
        }
        try {
            StatusRequestPacket sreq{};
            _statusReqQueue >> sreq;
            sendStatus();
        } catch (const shared::exception::TimeoutException&) {
        }
    }
}

std::size_t Kitchens::nb_cooks() const { return _nbCooks; }
std::size_t Kitchens::time_replace_ingredient() const {
    return _time_replace_ingredient;
}
double Kitchens::cooking_time() const { return _cooking_time; }

}  // namespace plazza
