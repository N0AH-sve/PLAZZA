#include "Parser.hpp"

#include <iostream>
#include <map>
#include <regex>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

#include "IPizza.hpp"
#include "WrongCommand.hpp"

namespace plazza::reception {
static const std::map<std::string, pizza::PizzaType> mapPizza = {
    {"regina", pizza::Regina},
    {"margarita", pizza::Margarita},
    {"americana", pizza::Americana},
    {"fantasia", pizza::Fantasia},
};

static const std::map<std::string, pizza::PizzaSize> mapPizzaSize = {
    {"S", pizza::S},   {"M", pizza::M},     {"L", pizza::L},
    {"XL", pizza::XL}, {"XXL", pizza::XXL},
};

bool Parser::getNumber(const std::string& word) {
    static const std::regex motif("^x[1-9][0-9]*;?$");

    return std::regex_match(word, motif);
}

std::vector<order> Parser::setOrder(const std::vector<std::string>& words) {
    std::vector<order> orders{};
    order orderTmp{};
    for (int i = 0; i < words.size(); i++) {
        auto word = words.at(i);
        if (i % 3 == 0 && mapPizza.contains(word)) {
            orderTmp.pizzaType = mapPizza.at(word);
        } else if (i % 3 == 1 && mapPizzaSize.contains(word)) {
            orderTmp.pizzaSize = mapPizzaSize.at(word);
        } else if (i % 3 == 2) {
            if (orderTmp.pizzaType == 0 || orderTmp.pizzaSize == 0 ||
                !getNumber(word) ||
                (i != words.size() - 1 && word.back() != ';')) {
                throw shared::exception::WrongCommand("Wrong command");
            }
            std::string_view number(word);
            number.remove_prefix(1);
            if (word.back() == ';') {
                number.remove_suffix(1);
            }
            try {
                orderTmp.quantity = std::stoi(std::string(number));
            } catch (...) {
                throw shared::exception::WrongCommand("Wrong command");
            }
            orders.push_back(orderTmp);
            orderTmp = {};
        }
    }
    return orders;
}

std::vector<order> Parser::getOrder() const { return _order; }

Parser::Parser(const std::string& cmd) {
    std::stringstream ss(cmd);
    std::string word;
    std::vector<std::string> words;

    while (ss >> word) {
        words.push_back(word);
    }
    if (words.empty() || words.size() % 3 != 0) {
        throw shared::exception::WrongCommand("Wrong command");
    }
    _order = setOrder(words);
}
}  // namespace plazza::reception
