cmake_minimum_required(VERSION 3.16)
project(lab-05 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab-05 main.cpp)

option(USE_ASAN "Собрать с AddressSanitizer" OFF)
if(USE_ASAN)
    if(MSVC)
        target_compile_options(lab-05 PRIVATE /fsanitize=address /Zi)
    else()
        target_compile_options(lab-05 PRIVATE -fsanitize=address -g)
        target_link_options(lab-05 PRIVATE -fsanitize=address)
    endif()
endif()