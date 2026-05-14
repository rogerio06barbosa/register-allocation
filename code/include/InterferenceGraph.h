//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H
#define DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H

#include "data_structures/Graph.h"

template <class T>
class InterferenceGraph {
private:
    Graph<T> graph;
    std::vector<Vertex<T> *> webs;
    std::string outputFile;

public:
    void loadData();
    void build();
    std::string createResults();

    /** @brief Gets the output file name. @return The file name string. */
    std::string getOutputFileName();
};

#endif //DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H