include(GoogleTest)

add_executable(unit_tests
        src/main.cpp
        src/TestParser.cpp
        src/ProcessTests.cpp
        src/ThreadTests.cpp
)

target_link_libraries(unit_tests PRIVATE
        gtest
        Reception
        Pizzas
        Process
        Thread
)

gtest_discover_tests(unit_tests)
