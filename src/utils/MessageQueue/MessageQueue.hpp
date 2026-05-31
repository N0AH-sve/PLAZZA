#pragma once
#include <fcntl.h>
#include <mqueue.h>
#include <sys/types.h>
#include <time.h>

#include <cerrno>
#include <stdexcept>
#include <string>

#include "../../Pizzas/IPizza.hpp"
#include "../../shared/exception/TimoutException.hpp"

namespace plazza {

struct StatusRequestPacket {};

struct PizzaPacket {
    pizza::PizzaType type;
    pizza::PizzaSize size;
    std::size_t kitchenId;
};

struct StatusPacket {
    std::size_t kitchenId;
    std::size_t activePizzas;
    std::size_t queuedPizzas;
    std::size_t nbCooks;
    std::size_t ingredients[pizza::INGREDIENT_COUNT];
};

template <typename T>
class MessageQueue {
  public:
    explicit MessageQueue(const std::string& name) : _name(name) {
        if (name.at(0) != '/') {
            throw std::runtime_error(
                "mqd_t is not a valid name, have to begin by the character "
                "slash.");
        }
        mq_attr attr{};
        attr.mq_flags = 0;
        attr.mq_maxmsg = 10;
        attr.mq_msgsize = sizeof(T);
        attr.mq_curmsgs = 0;
        _mqd = mq_open(_name.c_str(), O_CREAT | O_RDWR, 0644, &attr);
        if (_mqd == -1) {
            throw std::runtime_error("mqd_t cannot be created.");
        }
    }

    ~MessageQueue() {
        if (_mqd != -1) {
            mq_close(_mqd);
        }
    }

    MessageQueue(const MessageQueue&) = delete;
    MessageQueue& operator=(const MessageQueue&) = delete;

    MessageQueue(MessageQueue&& other) noexcept
        : _mqd(other._mqd), _name(std::move(other._name)) {
        other._mqd = -1;
    }

    MessageQueue& operator=(MessageQueue&& other) noexcept {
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

    MessageQueue& operator<<(const T& msg) {
        if (mq_send(_mqd, reinterpret_cast<const char*>(&msg), sizeof(T),
                    0) == -1) {
            throw std::runtime_error("MQueue: mq_send failed");
        }
        return *this;
    }

    MessageQueue& operator>>(T& msg) {
        timespec ts{};
        clock_gettime(CLOCK_REALTIME, &ts);

        const ssize_t ret = mq_timedreceive(
            _mqd, reinterpret_cast<char*>(&msg), sizeof(T), nullptr, &ts);

        if (ret < 0) {
            if (errno == ETIMEDOUT || errno == EAGAIN) {
                throw shared::exception::TimeoutException(
                    "mq_timedreceive timed out");
            }
            throw std::runtime_error("MQueue: mq_timedreceive failed");
        }
        return *this;
    }

    void unlink() const { mq_unlink(_name.c_str()); }
    [[nodiscard]] int getFd() const { return static_cast<int>(_mqd); }

  private:
    mqd_t _mqd{-1};
    std::string _name;
};

}  // namespace plazza
