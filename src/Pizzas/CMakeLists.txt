add_library(APizzaLib STATIC
        APizza.cpp
        APizza.hpp
        IPizza.hpp
)

target_include_directories(APizzaLib PUBLIC .)

add_subdirectory(PizzaKind)

add_library(Pizzas STATIC
        PizzaFactory.cpp
        PizzaFactory.hpp
)

target_include_directories(Pizzas PUBLIC .)
target_link_libraries(Pizzas PUBLIC PizzaKind APizzaLib)