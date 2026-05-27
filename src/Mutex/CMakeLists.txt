add_library(Mutex STATIC
        Mutex.cpp
)

target_include_directories(Mutex PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(Mutex PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
