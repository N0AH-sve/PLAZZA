add_library(Utils STATIC
        MessageQueue.cpp
        MessageQueue.cpp
)

target_include_directories(Utils PUBLIC .)
target_link_libraries(Utils PUBLIC ..)