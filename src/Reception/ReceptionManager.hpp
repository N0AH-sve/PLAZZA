#pragma once
#include <../utils/ErrorHandling/ErrorHandling.hpp>
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "../Process/Process.hpp"
#include "../utils/MessageQueue/MessageQueue.hpp"
#include "Parser.hpp"

namespace plazza::reception {

static constexpr std::string_view namePizzaReceptionQueue = "/reception_pizza";
static constexpr std::string_view nameStatusReceptionQueue = "/reception_status";

struct kitchenHandle {
    Process process;
    MessageQueue<PizzaPacket> messageQueue;
    MessageQueue<StatusRequestPacket> statusReqQueue;
    std::size_t nbActiveOrder;
    std::size_t kitchenId;
};

class ReceptionManager {
    std::vector<kitchenHandle> _kitchens;
    utils::programArgv _prgArgv;
    std::size_t _nextKitchen;
    MessageQueue<PizzaPacket> _receptionQueue;
    MessageQueue<StatusPacket> _statusResponseQueue;

  public:
    explicit ReceptionManager(const utils::programArgv& prgArgv);
    ~ReceptionManager();

    void run();

  private:
    void sendOrder(const order& cmd);
    void checkKitchensStatus();
    void updateKitchens(size_t kitchenId);
    void createKitchens();
    void statusCmd();
    [[nodiscard]] std::optional<std::size_t> getIdxOfKitchen() const;
    static bool checkIfOrder(const std::string& str);
};
}  // namespace plazza::reception
