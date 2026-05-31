add_library(Kitchens STATIC
        Kitchens.cpp
        Stock.cpp
        Stock.hpp
        Stock.hpp
)

target_include_directories(Kitchens PUBLIC .)
target_link_libraries(Kitchens PUBLIC Pizzas Cooks)

target_include_directories(Kitchens PUBLIC ../Pizzas)