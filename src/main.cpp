#include <iostream>

#include "Reception/ReceptionManager.hpp"
#include "utils/ErrorHandling/ErrorHandling.hpp"
int main(const int argc, char** argv) {
    auto prgArgv = plazza::utils::ErrorHandling::check_argument(argc, argv);

    if (!prgArgv) {
        std::cout << "Usage: ./plazza [multiplier for the cooking time of the "
                     "pizzas] [nb cook per kitchen] [cooking time in ms]"
                  << std::endl;
        return 84;
    }
    plazza::reception::ReceptionManager::run(prgArgv.value());
    return 0;
}
