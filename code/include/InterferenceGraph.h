//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H
#define DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H

#include <string>

#include "data_structures/Graph.h"
#include "RegisterAllocator.h"

using namespace std;

class InterferenceGraph {
    Graph<Web> graph;
    vector<Web> webs;

public:
    InterferenceGraph();
    InterferenceGraph(const vector<Web> &inputWebs);

    void build();
    void createResults();

    Graph<Web>& getGraph();
};

#endif //DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H