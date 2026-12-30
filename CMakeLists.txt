cmake_minimum_required(VERSION 4.3)
project(RaylibTetris)

set(CMAKE_CXX_STANDARD 26)
find_package(raylib CONFIG REQUIRED)
add_executable(RaylibTetris main.cpp
        Grid.h
        Grid.cpp
        block.h
        position.h
        position.cpp
        colors.h
        colors.cpp
        block.cpp
        game.h
        game.cpp
)

if(WIN32)
    target_sources(RaylibTetris PRIVATE app.rc)
endif()

target_link_libraries(RaylibTetris PRIVATE raylib)

if(MINGW)
    target_link_options(RaylibTetris PRIVATE
            -static-libgcc
            -static-libstdc++
            -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic
    )
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        target_link_options(RaylibTetris PRIVATE -mwindows)
    endif()
endif()