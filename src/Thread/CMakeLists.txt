add_library(Thread STATIC Thread.cpp)

target_include_directories(Thread PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
)
