
#pragma once
#include <../utils/ErrorHandling/ErrorHandling.hpp>

namespace plazza::reception {
class ReceptionManager {
  public:
    ReceptionManager() = delete;
    ~ReceptionManager() = delete;

    static void run(const utils::programArgv& prgArgv);
};
}  // namespace plazza::reception
