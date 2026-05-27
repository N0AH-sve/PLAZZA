#pragma once
#include <mqueue.h>

#include <string>

namespace plazza {

struct PizzaPacket {
    int type;
    int size;
};

class MessageQueue {
  public:
    explicit MessageQueue(const std::string &name);
    ~MessageQueue();

    MessageQueue &operator<<(const PizzaPacket &msg);
    MessageQueue &operator>>(PizzaPacket &msg);

  private:
    mqd_t _mqd;
    std::string _name;
};

}  // namespace plazza
