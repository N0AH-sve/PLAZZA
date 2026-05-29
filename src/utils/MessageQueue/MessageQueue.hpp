#pragma once
#include <mqueue.h>

#include <cstddef>
#include <string>

#include "../../Pizzas/IPizza.hpp"

namespace plazza {

struct PizzaPacket {
    pizza::PizzaType type;
    pizza::PizzaSize size;
    std::size_t kitchenName;
};

class MessageQueue {
  public:
    explicit MessageQueue(const std::string &name);
    ~MessageQueue();

    MessageQueue(const MessageQueue &) = delete;
    MessageQueue &operator=(const MessageQueue &) = delete;
    MessageQueue(MessageQueue &&other) noexcept;
    MessageQueue &operator=(MessageQueue &&other) noexcept;

    MessageQueue &operator<<(const PizzaPacket &msg);
    MessageQueue &operator>>(PizzaPacket &msg);

    void unlink() const;
    [[nodiscard]] int getFd() const;

  private:
    mqd_t _mqd;
    std::string _name;
};

}  // namespace plazza
