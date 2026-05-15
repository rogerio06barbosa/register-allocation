//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H
#define DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H

#include <string>

#include "data_structures/Graph.h"
#include "RegisterAllocator.h"

using namespace std;

template <class T>
class InterferenceGraph {
    Graph<T> graph;
    vector<Web> webs;

public:
    InterferenceGraph();
    InterferenceGraph(const vector<Web> &inputWebs);

    void loadData();
    void build();
    string createResults();
};

#endif //DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H