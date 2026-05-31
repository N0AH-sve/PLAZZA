add_library(PizzaKind STATIC
        Americana.cpp
        Americana.hpp
        Fantasia.cpp
        Fantasia.hpp
        Margarita.cpp
        Margarita.hpp
        Regina.cpp
        Regina.hpp
        Epizza.cpp
        Epizza.hpp
)

target_include_directories(PizzaKind PUBLIC .)

target_link_libraries(PizzaKind PUBLIC APizzaLib)