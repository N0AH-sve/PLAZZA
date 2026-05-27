include(GoogleTest)

add_executable(unit_tests
        src/main.cpp
        src/TestParser.cpp
)

target_link_libraries(unit_tests PRIVATE
        gtest
        Reception
        Pizzas
)

gtest_discover_tests(unit_tests)
