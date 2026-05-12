cmake_minimum_required(VERSION 3.16)
project(RegisterAlloc CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Wpedantic)

include_directories(include)

add_executable(registerAlloc
        src/main.cpp
        src/Web.cpp
        src/Parser.cpp
        src/RegisterAllocator.cpp
        src/Menu.cpp
)
