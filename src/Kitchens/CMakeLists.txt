add_library(Kitchens STATIC
        Kitchens.cpp
)

target_include_directories(Kitchens PUBLIC .)
target_link_libraries(Kitchens PUBLIC Pizzas Cooks)
