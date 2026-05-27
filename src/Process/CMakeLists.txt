add_library(Process STATIC Process.cpp)

target_include_directories(Process PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)
