add_library(Cooks STATIC
        Cook.cpp
        Cook.hpp
)

target_include_directories(Cooks PUBLIC .)
target_link_libraries(Cooks PUBLIC Kitchens)
