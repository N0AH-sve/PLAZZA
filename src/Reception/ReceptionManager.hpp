#pragma once
#include <sys/types.h>

#include <../utils/ErrorHandling/ErrorHandling.hpp>
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "../utils/MessageQueue/MessageQueue.hpp"
#include "Parser.hpp"

namespace plazza::reception {

static constexpr std::string nameReceptionQueue = "/reception";

struct kitchenHandle {
    pid_t pid;
    MessageQueue messageQueue;
    std::size_t nbActiveOrder;
    std::size_t kitchenId;
};

class ReceptionManager {
    std::vector<kitchenHandle> _kitchens;
    utils::programArgv _prgArgv;
    std::size_t _nextKitchen;
    MessageQueue _receptionQueue;

  public:
    explicit ReceptionManager(const utils::programArgv& prgArgv);
    ~ReceptionManager();

    void run();

  private:
    static bool checkIfOrder(const std::string& str);
    void sendOrder(const order& cmd);
    void checkKitchensStatus();
    void updateKitchens(size_t kitchenId);
    void createKitchens();
    [[nodiscard]] std::optional<std::size_t> getIdxOfKitchen() const;
};
}  // namespace plazza::reception
