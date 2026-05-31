#pragma once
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
    explicit Parser(const std::string& cmd);
    ~Parser() = default;
    [[nodiscard]] const std::vector<order>& getOrder() const;

  private:
    static bool getNumber(const std::string& word);
    static std::vector<order> setOrder(const std::vector<std::string>& words);

    std::vector<order> _order;
};
}  // namespace plazza::reception
