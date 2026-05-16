/**
* @file interferenceGraph.cpp
 * @brief Implementation of the InterferenceGraph class.
 */

#include "../include/InterferenceGraph.h"
#include "../include/RegisterAllocator.h"

#include <iostream>

using namespace std;

InterferenceGraph::InterferenceGraph() {}

InterferenceGraph::InterferenceGraph(const std::vector<Web>& inputWebs) {
    this->webs = inputWebs;
    this->graph = Graph<Web>();
}

void InterferenceGraph::build() {
    this->graph = Graph<Web>();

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
                graph.addEdge(webs[j], webs[i], 1);
            }
        }
    }

    cout << "Interference graph built with " << webs.size() << " nodes" << endl;
}

void InterferenceGraph::createResults() {
    for (auto v : graph.getVertexSet()) {
        if (v == nullptr) continue;

        for (auto& web : webs) {
            if (web.id == v->getInfo().id) {
                if (v->getColor() == -2 || v->getColor() == -1) {
                    web.assignedRegister = -1;
                } else {
                    web.assignedRegister = v->getColor();
                }
                break;
            }
        }
    }
}

Graph<Web>& InterferenceGraph::getGraph(){ return graph; }
vector<Web>& InterferenceGraph::getWebs() { return webs; }
