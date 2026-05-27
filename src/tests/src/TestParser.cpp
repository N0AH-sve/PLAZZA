#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "IPizza.hpp"
#include "Parser.hpp"
#include "WrongCommand.hpp"

namespace {
using plazza::reception::order;
using plazza::reception::Parser;

constexpr auto REGINA = static_cast<plazza::pizza::PizzaType>(1);
constexpr auto MARGARITA = static_cast<plazza::pizza::PizzaType>(2);
constexpr auto FANTASIA = static_cast<plazza::pizza::PizzaType>(8);

constexpr auto SIZE_S = static_cast<plazza::pizza::PizzaSize>(1);
constexpr auto SIZE_M = static_cast<plazza::pizza::PizzaSize>(2);
constexpr auto SIZE_XXL = static_cast<plazza::pizza::PizzaSize>(16);
}  // namespace

TEST(ParserNumber, AcceptsValidQuantities) {
    EXPECT_TRUE(Parser::getNumber("x1;"));
    EXPECT_TRUE(Parser::getNumber("x2;"));
    EXPECT_TRUE(Parser::getNumber("x42;"));
}

TEST(ParserNumber, RejectsInvalidQuantities) {
    EXPECT_FALSE(Parser::getNumber("x0;"));
    EXPECT_FALSE(Parser::getNumber("x;"));
    EXPECT_FALSE(Parser::getNumber("1x;"));
    EXPECT_FALSE(Parser::getNumber("x12"));
    EXPECT_FALSE(Parser::getNumber("x1a2;"));
}

TEST(ParserOrder, ParsesOneValidOrder) {
    const std::vector<std::string> words = {"regina", "XXL", "x2;"};

    const auto orders = Parser::getOrder(words);

    ASSERT_EQ(orders.size(), 1U);
    EXPECT_EQ(orders[0].pizzaType, REGINA);
    EXPECT_EQ(orders[0].pizzaSize, SIZE_XXL);
    EXPECT_EQ(orders[0].quantity, 2);
}

TEST(ParserOrder, ParsesMultipleValidOrders) {
    const std::vector<std::string> words = {"regina",    "XXL", "x2;",
                                            "fantasia",  "M",   "x32;",
                                            "margarita", "S",   "x111;"};

    const auto orders = Parser::getOrder(words);

    ASSERT_EQ(orders.size(), 3U);

    EXPECT_EQ(orders[0].pizzaType, REGINA);
    EXPECT_EQ(orders[0].pizzaSize, SIZE_XXL);
    EXPECT_EQ(orders[0].quantity, 2);

    EXPECT_EQ(orders[1].pizzaType, FANTASIA);
    EXPECT_EQ(orders[1].pizzaSize, SIZE_M);
    EXPECT_EQ(orders[1].quantity, 32);

    EXPECT_EQ(orders[2].pizzaType, MARGARITA);
    EXPECT_EQ(orders[2].pizzaSize, SIZE_S);
    EXPECT_EQ(orders[2].quantity, 111);
}

TEST(ParserOrder, ThrowOnIncompleteTriples) {
    const std::vector<std::string> words = {"regina", "XXL", "x2;", "fantasia"};

    EXPECT_THROW(Parser("regina XXL x2; fantasia"),
                 shared::exception::WrongCommand);
}

TEST(ParserConstructor, ThrowsOnTooShortCommand) {
    EXPECT_THROW(Parser(""), shared::exception::WrongCommand);
    EXPECT_THROW(Parser("regina XXL"), shared::exception::WrongCommand);
}

TEST(ParserConstructor, ThrowsOnWrongCommand) {
    EXPECT_THROW(Parser("regina XXXXL x42;"), shared::exception::WrongCommand);
    EXPECT_THROW(Parser("Regina xl x42;"), shared::exception::WrongCommand);
    EXPECT_THROW(Parser("regina XL x4245454554545a4;"),
                 shared::exception::WrongCommand);
    EXPECT_THROW(Parser("regina XL x42"), shared::exception::WrongCommand);
}

TEST(ParserConstructor, AcceptsACommandWithAtLeastThreeWords) {
    EXPECT_NO_THROW(Parser("regina XXL x2;"));
}
