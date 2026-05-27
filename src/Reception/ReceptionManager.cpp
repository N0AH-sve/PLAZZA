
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
        std::getline(std::cin, str);
        auto parser = Parser(str);
        std::vector<order> cmds;
        try {
            cmds = parser.getOrder();
        } catch (...) {
            std::cout << "S := TYPE SIZE NUMBER [; TYPE SIZE NUMBER]* \n "
                         "exemple: regina XXL x2; fantasia M x3; margarita S x1"
                      << std::endl;
            continue;
        }
        for (auto cmd : cmds) {
            std::cout << cmd.pizzaType << " " << cmd.pizzaSize << " "
                      << cmd.quantity << std::endl;
        }
    }
}

}  // namespace plazza::reception
