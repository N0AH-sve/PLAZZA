
#include "ReceptionManager.hpp"

#include <../parser/Parser.hpp>
#include <../utils/ErrorHandling/ErrorHandling.hpp>
#include <iostream>
#include <string>
#include <vector>

namespace plazza::reception {

void ReceptionManager::run(const utils::programArgv& prgArgv) {
    while (true) {
        std::string str;
        try {
            if (!std::getline(std::cin, str)) {
                return;
            }
            auto parser = Parser(str);
            const std::vector<order> cmds = parser.getOrder();

            for (auto cmd : cmds) {
                std::cout << cmd.pizzaType << " " << cmd.pizzaSize << " "
                          << cmd.quantity << std::endl;
            }
        } catch (...) {
            std::cout << "S := TYPE SIZE NUMBER [; TYPE SIZE NUMBER]* \n "
                         "example: regina XXL x2; fantasia M x3; margarita S x1"
                      << std::endl;
            continue;
        }
    }
}

}  // namespace plazza::reception
