cmake_minimum_required(VERSION 3.24)
project(DolphinProfile2612 VERSION 26.12.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(dolphin_profile
    src/main.cpp
    src/dolphin_profile.cpp
)
target_include_directories(dolphin_profile PRIVATE include)
