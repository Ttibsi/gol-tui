cmake_minimum_required(VERSION 3.30.0)
set(CMAKE_CXX_COMPILER "/usr/bin/clang++")
project(gol_tui LANGUAGES CXX)

option(RUN_TESTS "Run unit tests" OFF)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_compile_options(-Wall)
add_compile_options(-Wextra)

include(FetchContent)
fetchcontent_declare(
  rawterm
  GIT_REPOSITORY https://github.com/ttibsi/rawterm
  GIT_TAG        v4.0.7
)
fetchcontent_makeavailable(rawterm)

add_executable(gol_tui
    src/main.cpp
    src/game.cpp
)

include_directories(${PROJECT_SOURCE_DIR}/include)
target_link_libraries(gol_tui PUBLIC rawterm)

# Tests
fetchcontent_declare(
  willow
  GIT_REPOSITORY https://github.com/ttibsi/willow
  GIT_TAG        v0.0.1
)
fetchcontent_makeavailable(willow)

add_executable(test_exe tests/test.cpp src/game.cpp)
target_link_libraries(test_exe PUBLIC rawterm willow)
