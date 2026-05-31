#include "MessageQueue.hpp"

#include <bits/time.h>
#include <fcntl.h>
#include <mqueue.h>
#include <sys/types.h>
#include <time.h>

#include <cerrno>
#include <ctime>
#include <stdexcept>
#include <string>
#include <utility>

#include "../../shared/exception/AException.hpp"
#include "../../shared/exception/TimoutException.hpp"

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
    timespec ts{};
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += 5;

    const ssize_t ret = mq_timedreceive(_mqd, reinterpret_cast<char *>(&msg),
                                        sizeof(msg), nullptr, &ts);

    if (ret < 0) {
        if (errno == ETIMEDOUT) {
            throw shared::exception::TimeoutException(
                "mq_timedreceive timed out");
        }
        throw std::runtime_error("mq_timedreceive failed");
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

int MessageQueue::getFd() const { return _mqd; }

}  // namespace plazza
