#pragma once
#include <map>
#include <memory>

#include "IPizza.hpp"
namespace plazza {


class PizzaFactory {
public:
    PizzaFactory();
    [[nodiscard]] std::unique_ptr<pizza::IPizza> create(const std::string &name) const {
        if (_creators.contains(name)) {
            return _creators.at(name);
        }
        return nullptr;
    }

private:
    std::map<std::string, pizza::IPizza> _creators;
};
}  // namespace plazza

