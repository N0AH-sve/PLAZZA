add_library(Kitchens STATIC
        Kitchens.cpp
        Kitchens.cpp
        ThreadPool.cpp
        ThreadPool.hpp
)

target_include_directories(Kitchens PUBLIC .)
target_link_libraries(Kitchens PUBLIC Pizzas)

target_include_directories(Kitchens PUBLIC ../Pizzas)