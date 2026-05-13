cmake_minimum_required(VERSION 3.10)
project(DA2026_PRJ2_T07_G01)

set(CMAKE_CXX_STANDARD 17)

add_executable(Program
        source/algorithms/graphColoring.cpp
        include/algorithms/graphColoring.h
        include/data_structures/Graph.h
        include/RegisterAllocator.h
        include/interferenceGraph.h
        source/RegisterAllocator.cpp
        source/interferenceGraph.cpp
        include/CFG.h
        source/CFG.cpp
        include/BasicBlock.h
        source/BasicBlock.cpp
        include/Web.h
        source/Web.cpp
        include/parser.h
        source/parser.cpp
        source/main.cpp
)