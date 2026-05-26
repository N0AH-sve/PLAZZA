find_package(GTest REQUIRED)

add_executable(plazza_tests MutexTests.cpp)

target_link_libraries(plazza_tests PRIVATE
    GTest::GTest
    GTest::Main
    Mutex
)

target_include_directories(plazza_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

include(GoogleTest)
gtest_discover_tests(plazza_tests)
