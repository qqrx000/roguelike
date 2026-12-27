cmake_minimum_required(VERSION 4.4)
project(rogalic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(ENABLE_COVERAGE "Enable code coverage flags" OFF)

find_package(ftxui REQUIRED)
find_package(GTest REQUIRED)

add_library(rogalic_core
        src/entities.cpp
        src/map.cpp
        src/map_generator.cpp
        src/level_generator.cpp
        src/systems.cpp
        src/world.cpp
        src/game.cpp)
target_include_directories(rogalic_core PUBLIC include)
target_link_libraries(rogalic_core
        PUBLIC ftxui::screen
        PUBLIC ftxui::dom
        PUBLIC ftxui::component
)

add_executable(rogalic
        src/main.cpp
        src/input.cpp
        src/renderer.cpp)
target_link_libraries(rogalic PRIVATE rogalic_core)

enable_testing()
add_executable(rogalic_tests tests/world_test.cpp)
target_link_libraries(rogalic_tests
        PRIVATE rogalic_core
        PRIVATE GTest::gtest
        PRIVATE GTest::gtest_main
)

if(ENABLE_COVERAGE)
      if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
            target_compile_options(rogalic_core PRIVATE -O0 -g --coverage)
            target_link_options(rogalic_core PRIVATE --coverage)

            target_compile_options(rogalic_tests PRIVATE -O0 -g --coverage)
            target_link_options(rogalic_tests PRIVATE --coverage)
      endif()
endif()

include(GoogleTest)
gtest_discover_tests(rogalic_tests)