cmake_minimum_required(VERSION 3.10)
project(DA2026_PRJ2_T07_G01)

set(CMAKE_CXX_STANDARD 17)

add_executable(Program
        include/algorithms/GraphColoring.h
        include/data_structures/Graph.h
        include/BasicBlock.h
        include/CFG.h
        include/InterferenceGraph.h
        include/Menu.h
        include/Parser.h
        include/RegisterAllocator.h
        source/algorithms/GraphColoring.cpp
        source/BasicBlock.cpp
        source/InterferenceGraph.cpp
        source/main.cpp
        source/Menu.cpp
        source/Parser.cpp
        source/RegisterAllocator.cpp
)