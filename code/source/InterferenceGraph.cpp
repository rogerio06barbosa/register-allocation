/**
 * @file interferenceGraph.cpp
 * @brief Implementation of the InterferenceGraph class.
 *
 * Builds the web interference graph from the parsed live ranges and
 * provides the coloring result as a formatted output string.
 */

#include "../include/InterferenceGraph.h"

template <class T>
InterferenceGraph<T>::InterferenceGraph() {}

template <class T>
InterferenceGraph<T>::InterferenceGraph(const std::vector<Web>& inputWebs) {
    this->webs = inputWebs;

    for (const auto& web : webs) {
        graph.addVertex(web);
    }
}

template <class T>
void InterferenceGraph<T>::build() {
    // Aqui aplicarás a lógica de cruzar as linhas das webs
    // e fazer graph.addEdge(webA, webB)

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

            }
        }
    }

    cout << "Interference graph built with " << webs.size() << " nodes." << endl;
}

// Template class – all method bodies live in the header (interferenceGraph.h).
// Non-template helper functions that need a compilation unit go here.