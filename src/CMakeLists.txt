add_subdirectory(Cooks)
add_subdirectory(Kitchens)
add_subdirectory(Pizzas)
add_subdirectory(Reception)

add_subdirectory(shared)
add_subdirectory(utils)

add_executable(plazza_src
        main.cpp
)

set_target_properties(plazza_src PROPERTIES
        OUTPUT_NAME "plazza"
)

target_link_libraries(plazza_src PRIVATE Pizzas shared Reception Utils)
