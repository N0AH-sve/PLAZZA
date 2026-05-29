#pragma once
#include <condition_variable>
#include <cstddef>
#include <map>
#include <queue>
#include <vector>

#include "../../utils/MessageQueue/MessageQueue.hpp"
#include "../Cooks/Cook.hpp"
#include "IPizza.hpp"
#include "Stock.hpp"

namespace plazza {

struct Command {
    pizza::PizzaSize size;
    pizza::PizzaType type;
};

class Kitchens {
  public:
    Kitchens(const std::string& name, std::size_t nb_cooks,
             std::size_t time_replace_ingredient, std::size_t cooking_time,
             MessageQueue& messageQueueReception);
    ~Kitchens();

    [[nodiscard]] std::size_t id() const;
    [[nodiscard]] std::size_t nb_cooks() const;
    [[nodiscard]] std::size_t time_replace_ingredient() const;
    [[nodiscard]] std::size_t cooking_time() const;

    void threadFunction();
    void runKitchen();
    [[nodiscard]] bool canAccept() const;
    bool addPizza(Command cmd);

    void Start();
    void toShutDown();
    [[nodiscard]] MessageQueue getMessageQueue();

  private:
    std::string _name;
    Stock _stock;
    MessageQueue _messageQueueKitchen;
    MessageQueue& _messageQueueReception;
    std::mutex _mutex;
    std::queue<Command> _commands;
    std::condition_variable _cVariable;
    std::size_t _activePizzas{0};
    std::vector<std::thread> _threadsPool;
    bool _running{true};
    std::size_t _nbCooks;
    std::size_t _time_replace_ingredient;
    float _cooking_time;
    std::map<pizza::Ingredient, std::size_t> _ingredients;
};

}  // namespace plazza
