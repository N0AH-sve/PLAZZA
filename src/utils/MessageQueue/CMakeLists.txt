add_library(MessageQueue STATIC
        MessageQueue.cpp
        MessageQueue.hpp
)

target_include_directories(MessageQueue PUBLIC .)
