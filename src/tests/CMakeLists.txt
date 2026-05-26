include(GoogleTest)

add_executable(unit_tests
        src/main.cpp
        src/TestParser.cpp
)

target_link_libraries(unit_tests PRIVATE
        gtest_main
        Reception
        Pizzas
)

target_compile_definitions(unit_tests
        PRIVATE
        ROOT_DIR="${CMAKE_SOURCE_DIR}/"
)

gtest_discover_tests(unit_tests)
