#pragma once
#include <../utils/ErrorHandling/ErrorHandling.hpp>
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "../Process/Process.hpp"
#include "../utils/MessageQueue/MessageQueue.hpp"
#include "Parser.hpp"

namespace plazza::reception {

struct kitchenHandle {
    Process process;
    MessageQueue messageQueue;
    std::size_t nbActiveOrder;
};

class ReceptionManager {
    std::vector<kitchenHandle> _kitchens;
    utils::programArgv _prgArgv;
    std::size_t _nextKitchen;

  public:
    explicit ReceptionManager(const utils::programArgv& prgArgv);

    void run();

  private:
    static bool checkIfOrder(const std::string& str);
    void sendOrder(const order& cmd);
    void checkKitchensStatus();
    void createKitchens();
    [[nodiscard]] std::optional<std::size_t> getIdxOfKitchen() const;
};
}  // namespace plazza::reception
