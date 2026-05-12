add_subdirectory(PizzaKind)

add_library(Pizzas STATIC
        APizza.cpp
        APizza.hpp
        IPizza.hpp
)

target_include_directories(Pizzas PUBLIC .)
target_link_libraries(Pizzas PUBLIC PizzaKind)