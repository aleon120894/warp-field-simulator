cmake_minimum_required(VERSION 3.10)
project(WarpFieldSimulator)

set(CMAKE_CXX_STANDARD 17)

find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS} include)

add_executable(warp
    src/main.cpp
    src/warp_field.cpp
    src/starfield.cpp
)

target_link_libraries(warp ${SDL2_LIBRARIES})
