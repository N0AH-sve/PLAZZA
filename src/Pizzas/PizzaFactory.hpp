#pragma once

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>

#include "IPizza.hpp"

namespace plazza {

class PizzaFactory {
  public:
    PizzaFactory();

    [[nodiscard]] std::unique_ptr<pizza::IPizza> create(
        pizza::PizzaType name, pizza::PizzaSize size) const;

  private:
    using CreatorFunc =
        std::function<std::unique_ptr<pizza::IPizza>(pizza::PizzaSize)>;

    std::map<pizza::PizzaType, CreatorFunc> _creators;
};

}  // namespace plazza
