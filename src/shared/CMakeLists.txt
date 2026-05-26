set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_library(shared INTERFACE
        exception/AException.hpp
        exception/WrongCommand.hpp)

target_include_directories(shared INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/exception)
