set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_library(Reception STATIC
        parser/Parser.cpp
        parser/Parser.hpp
        ReceptionManager.cpp
        ReceptionManager.hpp)

target_include_directories(Reception PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/parser ${CMAKE_CURRENT_SOURCE_DIR}/../shared/exception ${CMAKE_CURRENT_SOURCE_DIR}/../Pizzas)

target_link_libraries(Reception PUBLIC Kitchens Process)

