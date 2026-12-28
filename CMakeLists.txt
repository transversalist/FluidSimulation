cmake_minimum_required(VERSION 4.3)
project(fluid)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
)
FetchContent_MakeAvailable(raylib)
set(CURSES_NEED_NCURSES TRUE)
find_package(Curses REQUIRED)

add_executable(fluid
        fluid.cpp)
target_link_libraries(fluid raylib)
target_link_libraries(fluid ${CURSES_LIBRARIES})
