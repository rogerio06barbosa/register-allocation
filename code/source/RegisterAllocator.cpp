//
// Created by roger on 13/05/2026.
//

#include "../include/RegisterAllocator.h"

template <class T>
void runBasicRegisterAllocation() {
    std::vector<Vertex<T> *> webs = parser.getWebs();

    InterferenceGraph ig(webs);
    ig.build();

    int result = greedyGraphColoringAlgorithm(&ig, getRegisters().size());

    ig.createResults();
}
