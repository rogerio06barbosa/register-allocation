//
// Created by roger on 13/05/2026.
//

#include "../include/RegisterAllocator.h"

template <class T>
void runBasicRegisterAllocation() {
    //std::vector<Vertex<T> *> webs = getWebs();

    //InterferenceGraph ig(webs);
    //ig.build();

    //int result = greedyGraphColoringAlgorithm(&ig, getRegisters().size());

    //ig.createResults();
}

/*
#include <iostream>
#include <algorithm>

using namespace std;

RegisterAllocator::RegisterAllocator() {}

void RegisterAllocator::loadData(const vector<Variable>& vars, const ProgramConfig& cfg) {
    this->variables = vars;
    this->config = cfg;
}

/**
 * TASK: Build Webs
 * Logic: For each variable, its live ranges are already "fused" by the parser.
 * Each fused LiveRange represents one "Web" (a candidate for a register).

void RegisterAllocator::buildWebs() {
    webs.clear();
    int webCounter = 0;

    for (const auto& var : variables) {
        for (const auto& range : var.liveRanges) {
            Web newWeb(webCounter++, var.name);
            for (int line : range.lines) {
                newWeb.allLines.insert(line);
            }
            webs.push_back(newWeb);
        }
    }
    cout << "Built " << webs.size() << " webs from " << variables.size() << " variables." << endl;
}

/**
 * TASK: Build Interference Graph
 * Logic: Two webs interfere (cannot have the same register) if they share
 * at least one program line number.

void RegisterAllocator::buildInterferenceGraph() {
    // Initialize a graph where each node is a Web ID
    interferenceGraph = Graph(webs.size(), false); // false = undirected

    for (size_t i = 0; i < webs.size(); ++i) {
        for (size_t j = i + 1; j < webs.size(); ++j) {
            bool interferes = false;

            // Check for any common line between Web I and Web J
            for (int line : webs[i].allLines) {
                if (webs[j].allLines.count(line)) {
                    interferes = true;
                    break;
                }
            }

            if (interferes) {
                // Add edge in the graph (node i and node j interfere)
                interferenceGraph.addEdge(i, j);
            }
        }
    }
    cout << "Interference graph built with " << webs.size() << " nodes." << endl;
}

/**
 * TASK: Allocate Registers (Graph Coloring)
 * Logic: Assign a "color" (register ID) to each node such that no two
 * connected nodes have the same color.

bool RegisterAllocator::allocateRegisters() {
    webToRegister.clear();
    int k = config.numRegisters;

    // Simple Greedy Coloring (matching the 'basic' algorithm requirement)
    for (size_t i = 0; i < webs.size(); ++i) {
        set<int> neighborRegisters;

        // Find registers already taken by neighbors
        for (int neighbor : interferenceGraph.getNeighbors(i)) {
            if (webToRegister.count(neighbor)) {
                neighborRegisters.insert(webToRegister[neighbor]);
            }
        }

        // Assign the lowest available register (0 to k-1)
        bool assigned = false;
        for (int r = 0; r < k; ++r) {
            if (neighborRegisters.find(r) == neighborRegisters.end()) {
                webToRegister[i] = r;
                assigned = true;
                break;
            }
        }

        if (!assigned) {
            cout << "Failed to allocate register for Web " << i << " (Variable " << webs[i].originalVariable << ")" << endl;
            // In a real 'spilling' algorithm, you would handle the spill here.
            return false;
        }
    }

    cout << "Success: All webs allocated to " << k << " registers." << endl;
    return true;
}

void RegisterAllocator::writeOutput(const string& outputFile) {
    // Implement your logic to write the webToRegister mapping to a file
    cout << "Results

*/