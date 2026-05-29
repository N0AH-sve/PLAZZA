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
        std::string_view name, pizza::PizzaSize size) const;

  private:
    using CreatorFunc =
        std::function<std::unique_ptr<pizza::IPizza>(pizza::PizzaSize)>;

    std::map<std::string, CreatorFunc> _creators;
};

}  // namespace plazza
