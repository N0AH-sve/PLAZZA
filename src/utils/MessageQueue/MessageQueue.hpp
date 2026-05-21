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

    void send(const PizzaMessage &msg) const;
    void receive(PizzaMessage &msg) const;

  private:
    mqd_t _mqd;
    std::string _name;
};

}  // namespace plazza
