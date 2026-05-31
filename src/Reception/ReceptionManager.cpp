
#include "ReceptionManager.hpp"

#include <unistd.h>

#include <chrono>
#include <cstddef>
#include <iostream>
#include <optional>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "../Kitchens/Kitchens.hpp"
#include "../Pizzas/IPizza.hpp"
#include "../Process/Process.hpp"
#include "../parser/Parser.hpp"
#include "../shared/exception/AException.hpp"
#include "../utils/CheckEntry/CheckEntry.hpp"
#include "../utils/ErrorHandling/ErrorHandling.hpp"
#include "../utils/Logger/Logger.hpp"
#include "../utils/MessageQueue/MessageQueue.hpp"
#include "TimoutException.hpp"
#include "WrongCommand.hpp"

namespace plazza::reception {

std::string trim(const std::string& str) {
    static constexpr std::string_view WHITESPACE = " \n\r\t\f\v";
    const size_t start = str.find_first_not_of(WHITESPACE);
    if (start == std::string::npos) {
        return "";
    }
    const size_t end = str.find_last_not_of(WHITESPACE);
    return str.substr(start, end - start + 1);
}

ReceptionManager::ReceptionManager(const utils::programArgv& prgArgv)
    : _prgArgv(prgArgv),
      _nextKitchen(0),
      _receptionQueue(std::string(namePizzaReceptionQueue)),
      _statusResponseQueue(std::string(nameStatusReceptionQueue)) {}

ReceptionManager::~ReceptionManager() {
    for (auto& kitchen : _kitchens) {
        kitchen.messageQueue.unlink();
        kitchen.statusReqQueue.unlink();
    }
    _receptionQueue.unlink();
    _statusResponseQueue.unlink();
}

bool ReceptionManager::checkIfOrder(const std::string& str) {
    return str != "status";
}

void ReceptionManager::createKitchens() {
    const std::string nameMsgQueue = "/kitchen_" + std::to_string(_nextKitchen);
    auto msgQueue = MessageQueue<PizzaPacket>(nameMsgQueue);
    auto statusReqQueue = MessageQueue<StatusRequestPacket>(nameMsgQueue + "_sreq");
    Process process([nameMsgQueue, prgArgv = _prgArgv] {
        Kitchens kitchen(nameMsgQueue, prgArgv.nbCook, prgArgv.cookingTime,
                         prgArgv.multiplier);
        kitchen.runKitchen();
        _exit(0);
    });
    process.start();
    utils::Logger::getInstance().info(
        "kitchen " + nameMsgQueue +
        " opened (pid=" + std::to_string(process.getPid()) + ")");
    _kitchens.push_back({.process = std::move(process),
                         .messageQueue = std::move(msgQueue),
                         .statusReqQueue = std::move(statusReqQueue),
                         .nbActiveOrder = 0,
                         .kitchenId = _nextKitchen});
    _nextKitchen++;
}

std::optional<std::size_t> ReceptionManager::getIdxOfKitchen() const {
    std::pair lowestKitchen{-1, -1};
    int i = 0;

    if (_kitchens.empty()) {
        return std::nullopt;
    }

    for (const auto& kitchen : _kitchens) {
        if (lowestKitchen.first > kitchen.nbActiveOrder ||
            lowestKitchen.second == -1) {
            lowestKitchen = {kitchen.nbActiveOrder, i};
        }
        i++;
    }
    if (lowestKitchen.first == -1 ||
        lowestKitchen.first >= _prgArgv.nbCook * 2) {
        return std::nullopt;
    }
    return lowestKitchen.second;
}

void ReceptionManager::sendOrder(const order& cmd) {
    auto packet = PizzaPacket{cmd.pizzaType, cmd.pizzaSize};
    for (int i = 0; i < cmd.quantity; ++i) {
        auto idx = getIdxOfKitchen();
        if (!idx.has_value()) {
            if (!_kitchens.empty()) {
                utils::Logger::getInstance().info(
                    "all kitchens at capacity, opening a new one");
            }
            try {
                createKitchens();
            } catch (...) {
                utils::Logger::getInstance().error("failed to create kitchen");
            }
            idx = getIdxOfKitchen();
        }
        if (!idx.has_value()) {
            throw shared::exception::WrongCommand(
                "Error while creating kitchens");
        }
        kitchenHandle& kitchen = _kitchens.at(idx.value());
        packet.kitchenId = kitchen.kitchenId;
        utils::Logger::getInstance().info(
            std::string("dispatching ") + pizza::pizzaTypeName(packet.type) +
            " " + pizza::pizzaSizeName(packet.size) + " to kitchen_" +
            std::to_string(kitchen.kitchenId) +
            " (pending: " + std::to_string(kitchen.nbActiveOrder + 1) + "/" +
            std::to_string(_prgArgv.nbCook * 2) + ")");
        kitchen.messageQueue << packet;
        kitchen.nbActiveOrder += 1;
    }
}

void ReceptionManager::checkKitchensStatus() {
    for (auto it = _kitchens.begin(); it != _kitchens.end();) {
        if (it->process.isRunning()) {
            ++it;
        } else {
            utils::Logger::getInstance().info(
                "kitchen process exited with pid " +
                std::to_string(it->process.getPid()));
            it->messageQueue.unlink();
            it->statusReqQueue.unlink();
            it = _kitchens.erase(it);
        }
    }
}

void ReceptionManager::updateKitchens(const std::size_t kitchenId) {
    for (auto& kitchen : _kitchens) {
        if (kitchen.kitchenId == kitchenId) {
            kitchen.nbActiveOrder--;
            utils::Logger::getInstance().info(
                "pizza ready from kitchen " + std::to_string(kitchenId) +
                " (pending: " + std::to_string(kitchen.nbActiveOrder) + ")");
            return;
        }
    }
}

void ReceptionManager::statusCmd() {
    static const std::string ingredientNames[] = {
        "Dough", "Tomato",   "Gruyere",     "Ham",       "Mushrooms",
        "Steak", "Eggplant", "Goat cheese", "Giant love"};

    if (_kitchens.empty()) {
        std::cout << "No active kitchens." << std::endl;
        return;
    }

    for (auto& k : _kitchens) {
        k.statusReqQueue << StatusRequestPacket{};
    }

    std::vector<StatusPacket> responses;
    responses.reserve(_kitchens.size());
    const auto deadline =
        std::chrono::steady_clock::now() + std::chrono::seconds(2);
    while (responses.size() < _kitchens.size() &&
           std::chrono::steady_clock::now() < deadline) {
        try {
            StatusPacket response{};
            _statusResponseQueue >> response;
            responses.push_back(response);
        } catch (shared::exception::TimeoutException&) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }

    std::cout << "=== Kitchen Status ===" << std::endl;
    for (const auto& [kitchenId, activePizzas, queuedPizzas, nbCooks,
                      ingredients] : responses) {
        const std::size_t cooking = activePizzas - queuedPizzas;
        std::cout << "Kitchen " << kitchenId << " | Cooks: " << cooking << "/"
                  << nbCooks << " active"
                  << ", Queue: " << queuedPizzas << " waiting" << std::endl;
        std::cout << "  Stock:";
        for (std::size_t i = 0; i < pizza::INGREDIENT_COUNT; ++i) {
            std::cout << " " << ingredientNames[i] << ":" << ingredients[i];
        }
        std::cout << std::endl;
    }
    std::cout << "======================" << std::endl;
}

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
            updateKitchens(packet.kitchenId);
        }
        if (!checkEntryCin.run()) {
            continue;
        }
        try {
            std::string rawStr;
            if (!std::getline(std::cin, rawStr)) {
                break;
            }
            const std::string str = trim(rawStr);

            if (str != "status") {
                auto parser = Parser(str);
                const std::vector<order>& cmds = parser.getOrder();
                for (const auto& cmd : cmds) {
                    sendOrder(cmd);
                }
            } else {
                statusCmd();
            }
        } catch (shared::exception::AException&) {
            std::cout << "S := TYPE SIZE NUMBER [; TYPE SIZE NUMBER]* \n"
                         "example: regina XXL x2; fantasia M x3; margarita S x1"
                      << std::endl;
        }
    }
}
}  // namespace plazza::reception
