//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H
#define DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H

#include <string>

#include "data_structures/Graph.h"

using namespace std;

struct Web;

class InterferenceGraph {
    Graph<Web> graph;
    vector<Web> webs;

public:
    InterferenceGraph();
    InterferenceGraph(const vector<Web> &inputWebs);

    bool checkWebsInterfere(const Web& a, const Web& b);
    void build();
    void createResults();

    Graph<Web>& getGraph();
    vector<Web>& getWebs();
};

#endif //DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H