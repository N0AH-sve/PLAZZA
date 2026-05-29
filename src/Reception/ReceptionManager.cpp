
#include "ReceptionManager.hpp"

#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <cstddef>
#include <iostream>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "../Kitchens/Kitchens.hpp"
#include "../parser/Parser.hpp"
#include "../shared/exception/AException.hpp"
#include "../utils/CheckEntry/CheckEntry.hpp"
#include "../utils/ErrorHandling/ErrorHandling.hpp"
#include "../utils/MessageQueue/MessageQueue.hpp"
#include "TimoutException.hpp"
#include "WrongCommand.hpp"

namespace plazza::reception {

ReceptionManager::ReceptionManager(const utils::programArgv& prgArgv)
    : _prgArgv(prgArgv),
      _nextKitchen(0),
      _receptionQueue(MessageQueue(nameReceptionQueue)) {}

ReceptionManager::~ReceptionManager() {
    for (auto& kitchen : _kitchens) {
        kitchen.messageQueue.unlink();
    }
    _receptionQueue.unlink();
}

bool ReceptionManager::checkIfOrder(const std::string& str) {
    return str != "status";
}

void ReceptionManager::createKitchens() {
    const std::string nameMsgQueue = "/kitchen_" + std::to_string(_nextKitchen);
    _nextKitchen++;
    const pid_t pid = fork();  // TODO: encapsulate that shit with a throw if
                               // that fail to create a fork (pid < 0)

    if (pid == 0) {
        const Kitchens kitchen(nameMsgQueue, _prgArgv.nbCook,
                               _prgArgv.cookingTime, _prgArgv.multiplier);
        kitchen.run();
        _exit(0);
    }
    if (pid > 0) {
        auto msgQueue = MessageQueue(nameMsgQueue);
        _kitchens.push_back({pid, std::move(msgQueue), 0, _nextKitchen});
    }
}

std::optional<std::size_t> ReceptionManager::getIdxOfKitchen() const {
    std::pair lowestKitchen{-1, -1};
    int i = 0;

    for (const auto& kitchen : _kitchens) {
        if (lowestKitchen.first > kitchen.nbActiveOrder ||
            lowestKitchen.second == -1) {
            lowestKitchen = {kitchen.nbActiveOrder, i};
        }
        i++;
    }
    if (lowestKitchen.first == -1 ||
        lowestKitchen.first > _prgArgv.nbCook * 2) {
        return std::nullopt;
    }
    return lowestKitchen.second;
}

void ReceptionManager::sendOrder(
    const order& cmd) {  // TODO: check que j'envoie bien une pizza par une
                         // pizza au kitchen et pass en envoyer trop
    auto idx = getIdxOfKitchen();
    if (_kitchens.empty() || !idx) {
        try {
            createKitchens();
        } catch (...) {
            std::cout << "Error while creating kitchens" << std::endl;
        }
        idx = getIdxOfKitchen();
    }
    if (!idx.has_value()) {
        std::cout << "Error while creating kitchens" << std::endl;
        throw shared::exception::WrongCommand("Error while creating kitchens");
    }
    kitchenHandle& kitchen = _kitchens.at(idx.value());

    const auto packet = PizzaPacket{cmd.pizzaType, cmd.pizzaSize};
    kitchen.messageQueue << packet;
    kitchen.nbActiveOrder += cmd.quantity;
}

void ReceptionManager::checkKitchensStatus() {
    for (auto it = _kitchens.begin(); it != _kitchens.end();) {
        int status = 0;
        const pid_t pid = waitpid(it->pid, &status,
                                  WNOHANG);  // TODO: encapsulate this shit
        if (pid == 0) {
            ++it;
        } else if (it->pid == pid) {
            std::cout << "kitchen process exited with pid " << pid << std::endl;
            it = _kitchens.erase(it);
        } else {
            ++it;
        }
    }
}

void ReceptionManager::updateKitchens(const std::size_t kitchenId) {
    for (auto& kitchen : _kitchens) {
        if (kitchen.kitchenId == kitchenId) {
            kitchen.nbActiveOrder--;
            std::cout << "COUCOU " << kitchenId << " : "
                      << kitchen.nbActiveOrder << std::endl;
            return;
        }
    }
}

// void ReceptionManager::statusCmd(){}

void ReceptionManager::run() {
    auto checkEntryCin = utils::CheckEntry(STDIN_FILENO);
    auto checkEntryReception = utils::CheckEntry(_receptionQueue.getFd());
    while (true) {
        checkKitchensStatus();
        if (checkEntryReception.run()) {
            PizzaPacket packet{};
            try {
                _receptionQueue >> packet;
            } catch (shared::exception::TimeoutException&) {
                continue;
            }
            updateKitchens(packet.kitchenName);
        }
        if (!checkEntryCin.run()) {
            continue;
        }
        try {
            std::string str;
            if (!std::getline(std::cin, str)) {
                break;
            }

            if (str != "status") {
                auto parser = Parser(str);
                const std::vector<order>& cmds = parser.getOrder();
                for (const auto& cmd : cmds) {
                    sendOrder(cmd);
                }
            } else {
                std::cout << "coucou" << std::endl;
            }
        } catch (shared::exception::AException&) {
            std::cout << "S := TYPE SIZE NUMBER [; TYPE SIZE NUMBER]* \n"
                         "example: regina XXL x2; fantasia M x3; margarita S x1"
                      << std::endl;
        }
    }
}
}  // namespace plazza::reception
