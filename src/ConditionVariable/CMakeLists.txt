add_library(ConditionVariable STATIC
        ConditionVariable.cpp
)

target_include_directories(ConditionVariable PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(ConditionVariable PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)

target_link_libraries(ConditionVariable PUBLIC Mutex)

