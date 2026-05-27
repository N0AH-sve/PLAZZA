cmake_minimum_required(VERSION 3.28)

set(NAME "plazza")

project(
        ${NAME}
        VERSION 1.0.0
        LANGUAGES CXX
)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

option(ENABLE_COVERAGE "Enable coverage reporting" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_SHARED_LIBRARY_PREFIX "")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

include(SetupGoogleTest)
setup_googletest()

add_subdirectory(src)
if (TARGET gtest_main)
    enable_testing()
    add_subdirectory(src/tests)
endif ()
# add_subdirectory(tests)