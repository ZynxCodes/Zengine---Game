Specify the minimum version of CMake required

cmake_minimum_required(VERSION 3.10)

Define the project name

project(SimpleGameEngine CXX)

Set the C++ standard to C++17 or newer

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

Define the source files

set(SOURCE_FILES
main.cpp
GameEngine.cpp
)

Add the executable

add_executable(GameEngineApp ${SOURCE_FILES} GameEngine.h)

--- EXAMPLE FOR LINKING SDL2 (Required for a functional game loop/window) ---

You would need to install SDL2 development libraries on your system first.

Find the SDL2 package

find_package(SDL2 REQUIRED)

If SDL2 is found, link against it

if (SDL2_FOUND)

target_include_directories(GameEngineApp PUBLIC ${SDL2_INCLUDE_DIR})

target_link_libraries(GameEngineApp ${SDL2_LIBRARY})

else()

message(WARNING "SDL2 not found. The engine will run, but with placeholder windowing.")

endif()