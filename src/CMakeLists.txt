add_subdirectory(Cooks)
add_subdirectory(Kitchens)
add_subdirectory(Pizzas)
add_subdirectory(Reception)

add_subdirectory(Process)
add_subdirectory(Thread)
add_subdirectory(Mutex)
add_subdirectory(ConditionVariable)


add_subdirectory(shared)
add_subdirectory(utils)

add_library(plazza_src INTERFACE)
target_link_libraries(plazza_src INTERFACE Pizzas Process Mutex ConditionVariable shared Reception)
target_link_libraries(plazza_src INTERFACE Pizzas Process Thread shared Reception)
