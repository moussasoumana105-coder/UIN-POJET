cmake_minimum_required(VERSION 3.16)
project(uin_labo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(nlohmann_json)

add_library(uinlabo_core
    src/logiciel.cpp
    src/poste.cpp
    src/laboratoire.cpp
    src/persistence.cpp
)
target_include_directories(uinlabo_core PUBLIC include)
target_compile_options(uinlabo_core PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(uinlabo_core PUBLIC nlohmann_json::nlohmann_json)

add_executable(uin-labo app/main.cpp)
target_link_libraries(uin-labo PRIVATE uinlabo_core)
