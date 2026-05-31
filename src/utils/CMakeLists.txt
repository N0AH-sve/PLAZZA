add_subdirectory(MessageQueue)
add_subdirectory(ErrorHandling)
add_subdirectory(CheckEntry)
add_subdirectory(Logger)

add_library(Utils INTERFACE)

target_include_directories(Utils INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(Utils INTERFACE MessageQueue ErrorHandling CheckEntry Logger)
