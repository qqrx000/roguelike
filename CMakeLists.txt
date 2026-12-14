cmake_minimum_required(VERSION 4.4)
project(rogalic)

set(CMAKE_CXX_STANDARD 20)

find_package(ftxui REQUIRED)

add_executable(rogalic
        src/game.cpp
        src/renderer.cpp
        src/world.cpp
        src/entities.cpp
        src/input.cpp
        src/map.cpp
        src/map_generator.cpp
        src/systems.cpp
        src/level_generator.cpp
      )

target_link_libraries(rogalic
        PRIVATE ftxui::screen
        PRIVATE ftxui::dom
        PRIVATE ftxui::component
)


