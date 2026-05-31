#pragma once
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <map>
#include <queue>
#include <vector>

#include "../utils/MessageQueue/MessageQueue.hpp"
#include "IPizza.hpp"
#include "Stock.hpp"

namespace plazza {
static constexpr std::string_view nameReceptionQueue = "/reception_pizza";
class Kitchens {
  public:
    Kitchens(const std::string& name, std::size_t nb_cooks,
             std::size_t time_replace_ingredient, double cooking_time);
    ~Kitchens();

    [[nodiscard]] std::size_t nb_cooks() const;
    [[nodiscard]] std::size_t time_replace_ingredient() const;
    [[nodiscard]] double cooking_time() const;

    void threadFunction();
    void runKitchen();
    [[nodiscard]] bool canAccept() const;
    bool addPizza(PizzaPacket cmd);

  private:
    void sendStatus();
    [[nodiscard]] StatusPacket buildStatusPacket();

    std::string _name;
    std::size_t _kitchenId{0};
    Stock _stock;
    MessageQueue<PizzaPacket> _messageQueueKitchen;
    MessageQueue<StatusRequestPacket> _statusReqQueue;
    MessageQueue<PizzaPacket> _receptionQueue{std::string(nameReceptionQueue)};
    MessageQueue<StatusPacket> _statusRespQueue{"/reception_status"};
    std::mutex _mutex;
    std::queue<PizzaPacket> _commands;
    std::condition_variable _cVariable;
    std::size_t _activePizzas{0};
    std::vector<std::thread> _threadsPool;
    bool _running{true};
    std::size_t _nbCooks;
    std::size_t _time_replace_ingredient;
    double _cooking_time;
    std::map<pizza::Ingredient, std::size_t> _ingredients;
    std::chrono::time_point<std::chrono::steady_clock> _lastActiveTime;
    bool _isInactive{true};
};

}  // namespace plazza
