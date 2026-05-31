#include <exception>
#include <filesystem>
#include <iostream>

#include "Reception/ReceptionManager.hpp"
#include "utils/ErrorHandling/ErrorHandling.hpp"
#include "utils/Logger/Logger.hpp"

int main(const int argc, char** argv) {
    const auto prgArgv =
        plazza::utils::ErrorHandling::check_argument(argc, argv);

    if (!prgArgv) {
        std::cout << "Usage: ./plazza [multiplier for the cooking time of the "
                     "pizzas] [nb cook per kitchen] [cooking time in ms]"
                  << std::endl;
        return 84;
    }
    std::filesystem::create_directories("logs");
    plazza::utils::Logger::getInstance().setLogFile("logs/plazza.log");
    auto reception = plazza::reception::ReceptionManager(prgArgv.value());
    // try {
    reception.run();
    // } catch (const std::exception&) {
    //     return 84;
    // }
    return 0;
}
