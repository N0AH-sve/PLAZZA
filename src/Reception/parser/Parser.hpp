#pragma once
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "IPizza.hpp"

namespace plazza::reception {

struct order {
    pizza::PizzaType pizzaType;
    pizza::PizzaSize pizzaSize;
    int quantity;
};

class Parser {
  public:
    static bool getNumber(const std::string& word);
    static std::vector<order> getOrder(const std::vector<std::string>& words);
    explicit Parser(const std::string& cmd);
    ~Parser() = default;

  private:
    std::vector<order> _order;
};
}  // namespace plazza::reception
