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

add_executable(plazza_src
        main.cpp
)

set_target_properties(plazza_src PROPERTIES
        OUTPUT_NAME "plazza"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}"
)

target_link_libraries(plazza_src PRIVATE Pizzas Process Thread Mutex ConditionVariable shared Reception Utils)
