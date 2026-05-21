//
// Created by noah on 21/05/2026.
//

#include "../MessageQueue.hpp"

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

    if (name.at(0) == '/') {
        throw std::runtime_error(
            "mqd_t is not a valid name, have to begin by the character slash.");
    }
    mqd = mq_open(_name.c_str(), O_CREAT, O_EXCL, attr);
    if (mqd == -1) {
        throw std::runtime_error("mqd_t cannot be created.");
    }
    _mqd = mqd;
}

void MessageQueue::send(const PizzaMessage &msg) const {
    if (mq_send(_mqd, reinterpret_cast<const char *>(&msg),
                sizeof(PizzaMessage), 0) == -1) {
        throw std::runtime_error("error in sending");
    }
}

void MessageQueue::receive(PizzaMessage &msg) const {
    ssize_t bytes = mq_receive(_mqd, reinterpret_cast<char *>(&msg),
                               sizeof(PizzaMessage), nullptr);

    if (bytes == -1) {
        throw std::runtime_error("error in  receive: ");
    }
}

MessageQueue::~MessageQueue() {
    mq_close(_mqd);
    mq_unlink(_name.c_str());
}

}  // namespace plazza
