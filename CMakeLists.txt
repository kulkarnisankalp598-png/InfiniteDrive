cmake_minimum_required(VERSION 3.16)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
project(CarGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG        5.0
)
FetchContent_MakeAvailable(raylib)

add_executable(CarGame
        src/main.cpp
        src/Game.cpp
        src/Road.cpp
        src/Car.cpp
        src/Season.cpp
        src/DayNight.cpp
        src/Effects.cpp
        src/Audio.cpp
        src/OncomingTraffic.cpp
)

target_include_directories(CarGame PRIVATE include)
target_link_libraries(CarGame PRIVATE raylib)

if(WIN32)
    target_link_libraries(CarGame PRIVATE winmm)
endif()