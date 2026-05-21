#pragma once
#include <mqueue.h>

#include <string>

namespace plazza {

struct PizzaMessage {
    int type;
    int size;
};

class MessageQueue {
  public:
    explicit MessageQueue(const std::string &name);
    ~MessageQueue();

    MessageQueue &operator<<(const PizzaMessage &msg);
    MessageQueue &operator>>(PizzaMessage &msg);

  private:
    mqd_t _mqd;
    std::string _name;
};

}  // namespace plazza
