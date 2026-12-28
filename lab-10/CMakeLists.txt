cmake_minimum_required(VERSION 3.16)
project(lab_10 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab_10 main.cpp)

if(MSVC)
    target_compile_options(lab_10 PRIVATE /W4)
else()
    target_compile_options(lab_10 PRIVATE -Wall -Wextra -Wpedantic)
endif()
