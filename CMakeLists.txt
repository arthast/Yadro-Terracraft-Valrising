cmake_minimum_required(VERSION 3.16)

project(YadroTerracraftValrising LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(terracraft
    src/main.cpp
    src/bot/alice_bot.cpp
    src/bot/paths.cpp
    src/io/input.cpp
    src/io/result_writer.cpp
    src/map/dungeon.cpp
    src/map/room.cpp
    src/map/visit_map.cpp
    src/resources/resource.cpp
    src/simulation/game_stats.cpp
    src/simulation/simulation.cpp
)

target_compile_options(terracraft PRIVATE
    -Wall
    -Wextra
)
