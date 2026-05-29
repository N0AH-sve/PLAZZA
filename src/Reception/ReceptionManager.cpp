
#include "ReceptionManager.hpp"

#include <unistd.h>

#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "../Kitchens/Kitchens.hpp"
#include "../Process/Process.hpp"
#include "../parser/Parser.hpp"
#include "../shared/exception/AException.hpp"
#include "../utils/CheckEntry/CheckEntry.hpp"
#include "../utils/ErrorHandling/ErrorHandling.hpp"
#include "../utils/MessageQueue/MessageQueue.hpp"

namespace plazza::reception {

ReceptionManager::ReceptionManager(const utils::programArgv& prgArgv)
    : _prgArgv(prgArgv), _nextKitchen(0) {}

bool ReceptionManager::checkIfOrder(const std::string& str) {
    return str != "status";
}

void ReceptionManager::createKitchens() {
    const std::string nameMsgQueue = "/kitchen_" + std::to_string(_nextKitchen);
    _nextKitchen++;
    auto msgQueue = MessageQueue(nameMsgQueue);
    Process process([nameMsgQueue, prgArgv = _prgArgv] {
        const Kitchens kitchen(nameMsgQueue, prgArgv.nbCook,
                               prgArgv.cookingTime, prgArgv.multiplier);
        kitchen.run();
        _exit(0);
    });
    process.start();
    _kitchens.push_back({.process = std::move(process),
                         .messageQueue = std::move(msgQueue),
                         .nbActiveOrder = 0});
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

void ReceptionManager::sendOrder(const order& cmd) {
    auto idx = getIdxOfKitchen();
    if (_kitchens.empty() || !idx) {
        try {
            createKitchens();
        } catch (...) {
            std::cout << "Error while creating kitchens" << std::endl;
        }
        idx = getIdxOfKitchen();
    }
    kitchenHandle& kitchen = _kitchens.at(idx.value());

    const auto packet = PizzaPacket{cmd.pizzaType, cmd.pizzaSize};
    for (int i = 0; i < cmd.quantity; ++i) {
        kitchen.messageQueue << packet;
    }
    kitchen.nbActiveOrder += cmd.quantity;
}

void ReceptionManager::checkKitchensStatus() {
    for (auto it = _kitchens.begin(); it != _kitchens.end();) {
        if (it->process.isRunning()) {
            ++it;
        } else {
            std::cout << "kitchen process exited with pid "
                      << it->process.getPid() << std::endl;
            it = _kitchens.erase(it);
        }
    }
}

// void ReceptionManager::statusCmd(){}

void ReceptionManager::run() {
    auto checkEntry = utils::CheckEntry(STDIN_FILENO);
    while (true) {
        checkKitchensStatus();
        if (!checkEntry.run()) {
            continue;
        }
        try {
            std::string str;
            if (!std::getline(std::cin, str)) {
                return;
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
