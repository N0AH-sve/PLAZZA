add_subdirectory(Cooks)
add_subdirectory(Kitchens)
add_subdirectory(Pizzas)
add_subdirectory(Process)
add_subdirectory(utils)
# add_subdirectory(Reception)

add_library(plazza_src INTERFACE)
target_link_libraries(plazza_src INTERFACE Pizzas Process)