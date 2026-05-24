cmake_minimum_required(VERSION 3.15)
project(tetris CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(unofficial-pdcurses CONFIG REQUIRED)

add_executable(tetris src/main.cpp)

target_link_libraries(tetris PRIVATE unofficial::pdcurses::pdcurses)