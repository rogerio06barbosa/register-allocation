/**
* @file interferenceGraph.cpp
 * @brief Implementation of the InterferenceGraph class.
 */

#include "../include/InterferenceGraph.h"
#include <iostream>

using namespace std;

InterferenceGraph::InterferenceGraph() {}

InterferenceGraph::InterferenceGraph(const std::vector<Web>& inputWebs) {
    this->webs = inputWebs;
}

void InterferenceGraph::build() {
    for (const auto& web : webs) {
        graph.addVertex(web);
    }

    for (size_t i = 0; i < webs.size(); ++i) {
        for (size_t j = i + 1; j < webs.size(); ++j) {
            bool interferes = false;

            for (int line : webs[i].lr.lines) {
                if (webs[j].lr.lines.count(line)) {
                    interferes = true;
                    break;
                }
            }

            if (interferes) {
                graph.addEdge(webs[i], webs[j], 1);
            }
        }
    }

    cout << "Interference graph built with " << webs.size() << " nodes" << endl;
}

void InterferenceGraph::createResults() {
    for (auto& web : webs) {
        auto vertex = graph.findVertex(web);

        if (vertex != nullptr) {
            web.assignedRegister = vertex->getColor();
        }
    }
}

Graph<Web>& InterferenceGraph::getGraph(){
    return graph;
}