add_library(Mutex STATIC
        Mutex.cpp
)

target_include_directories(Mutex PUBLIC .)
target_include_directories(Mutex PUBLIC ..)
