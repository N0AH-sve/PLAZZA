#include "MessageQueue.hpp"

#include <fcntl.h>
#include <mqueue.h>
#include <sys/types.h>

#include <stdexcept>
#include <string>
#include <utility>

namespace plazza {

MessageQueue::MessageQueue(const std::string &name) : _name(name) {
    mqd_t mqd = 0;
    mq_attr attr{};
    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = sizeof(PizzaPacket);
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

MessageQueue &MessageQueue::operator<<(const PizzaPacket &msg) {
    if (mq_send(_mqd, reinterpret_cast<const char *>(&msg), sizeof(PizzaPacket),
                0) == -1) {
        throw std::runtime_error("error in  mq_send");
                }
    return *this;
}

MessageQueue &MessageQueue::operator>>(PizzaPacket &msg) {
    unsigned int prio = 0;

    ssize_t const bytes = mq_receive(_mqd, reinterpret_cast<char *>(&msg),
                                     sizeof(PizzaPacket), &prio);

    if (bytes == -1) {
        throw std::runtime_error("error   in mq_receive");
    }
    return *this;
}

void MessageQueue::unlink() const { mq_unlink(_name.c_str()); }

MessageQueue::~MessageQueue() {
    if (_mqd != -1) {
        mq_close(_mqd);
    }
}

MessageQueue::MessageQueue(MessageQueue &&other) noexcept
    : _mqd(other._mqd), _name(std::move(other._name)) {
    other._mqd = -1;
}

MessageQueue &MessageQueue::operator=(MessageQueue &&other) noexcept {
    if (this != &other) {
        if (_mqd != -1) {
            mq_close(_mqd);
        }

        _mqd = other._mqd;
        _name = std::move(other._name);

        other._mqd = -1;
    }
    return *this;
}

}  // namespace plazza