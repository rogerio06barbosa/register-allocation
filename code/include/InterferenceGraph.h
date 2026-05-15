//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H
#define DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H

#include "data_structures/Graph.h"

using namespace std;

template <class T>
class InterferenceGraph {
private:
    Graph<T> graph;
    vector<Vertex<T> *> webs;
    string outputFile;

public:
    void loadData();
    void build();
    string createResults();

    /** @brief Gets the output file name. @return The file name string. */
    string getOutputFileName();
};

#endif //DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H