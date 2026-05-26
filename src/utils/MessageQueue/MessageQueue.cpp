//
// Created by noah on 21/05/2026.
//

#include "MessageQueue.hpp"

#include <mqueue.h>

#include <stdexcept>

namespace plazza {

MessageQueue::MessageQueue(const std::string &name) : _name(name) {
    mqd_t mqd;
    struct mq_attr attr;
    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = sizeof(PizzaMessage);
    attr.mq_curmsgs = 0;

    if (name.at(0) != '/') {
        throw std::runtime_error(
            "mqd_t is not a valid name, have to begin by the character slash.");
    }
    mqd = mq_open(_name.c_str(), O_CREAT | O_RDWR, 0644, &attr);
    if (mqd == -1) {
        throw std::runtime_error("mqd_t cannot be created.");
    }
    _mqd = mqd;
}

MessageQueue &MessageQueue::operator<<(const PizzaMessage &msg) {
    if (mq_send(_mqd, reinterpret_cast<const char *>(&msg),
                sizeof(PizzaMessage), 0) == -1) {
        throw std::runtime_error("error in  mq_send");
    }
    return *this;
}

MessageQueue &MessageQueue::operator>>(PizzaMessage &msg) {
    unsigned int prio = 0;

    ssize_t const bytes = mq_receive(_mqd, reinterpret_cast<char *>(&msg),
                                     sizeof(PizzaMessage), &prio);

    if (bytes == -1) {
        throw std::runtime_error("error   in mq_receive");
    }
    return *this;
}

MessageQueue::~MessageQueue() {
    mq_close(_mqd);
    mq_unlink(_name.c_str());
}

}  // namespace plazza
