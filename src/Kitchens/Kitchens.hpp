#pragma once
#include <condition_variable>
#include <cstddef>
#include <map>
#include <queue>
#include <vector>

#include "../Cooks/Cook.hpp"
#include "IPizza.hpp"
#include "Stock.hpp"
#include "../../utils/MessageQueue/MessageQueue.hpp"

namespace plazza {

struct Command {
    pizza::PizzaSize size;
    pizza::PizzaType type;
};

class Kitchens {
  public:
    Kitchens(std::size_t id, std::size_t nb_cooks,
             std::size_t time_replace_ingredient, std::size_t cooking_time);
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

    std::size_t _id;
    Stock _stock;
    MessageQueue _messageQueue;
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

    std::thread _threadTimer;
    std::time_t _start{0};
    std::time_t _actualTime{0};
    std::time_t _working_time{0};
};

}  // namespace plazza
