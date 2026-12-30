cmake_minimum_required(VERSION 3.20)

project(uin_laboratoires VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Bibliothèque principale
add_library(uin_laboratoires
    src/poste.cpp
    src/laboratoire.cpp
    src/incident.cpp
    src/parc.cpp
    src/reservation.cpp
    src/stockage.cpp
    src/rapport.cpp
    src/menu.cpp
)

target_include_directories(uin_laboratoires PUBLIC include)

# Options de compilation
if(MSVC)
    target_compile_options(uin_laboratoires PUBLIC /W4 /permissive-)
else()
    target_compile_options(uin_laboratoires PUBLIC
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wconversion
    )
endif()

# Application principale
add_executable(uin-laboratoires app/main.cpp)

target_link_libraries(uin-laboratoires PRIVATE uin_laboratoires)

# Tests
enable_testing()

foreach(test verification verification_domaine verification_stockage)
    add_executable(${test} tests/${test}.cpp)
    target_link_libraries(${test} PRIVATE uin_laboratoires)
    add_test(NAME ${test} COMMAND ${test})
endforeach()c
