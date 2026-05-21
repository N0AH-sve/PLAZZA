add_subdirectory(MessageQueue)



target_include_directories(Utils PUBLIC .)
target_link_libraries(Utils PUBLIC MessageQueue)