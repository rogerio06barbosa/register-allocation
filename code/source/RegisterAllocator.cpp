/**
 * @file RegisterAllocator.cpp
 * @brief Stub implementations for register allocation algorithm runners.
 *
 * Each function is called from main.cpp after loading input data.
 * The actual interference-graph construction and graph-coloring logic
 * will be implemented in InterferenceGraph and GraphColoring modules.
 */

#include "../include/RegisterAllocator.h"

#include <iostream>

using namespace std;

/**
 * @brief Runs the basic (greedy) graph-coloring register allocation.
 *
 * Attempts to colour the interference graph with the configured number
 * of registers using the greedy algorithm described in the project spec.
 * Reports failure to the console if allocation is infeasible.
 *
 * Time Complexity: O(V + E) per iteration of the Chaitin-style simplification,
 * repeated at most V times → O(V^2 + VE) overall.
 */
void runBasicRegisterAllocation() {
    cout << "  [Basic] Running basic register allocation...\n";
    cout << "  (TODO: implement interference graph + greedy graph colouring)\n";
}

/**
 * @brief Runs register allocation with web spilling.
 *
 * If the basic algorithm fails, selects up to K webs to spill to memory
 * (K = config.algorithmParam) and retries colouring on the reduced graph.
 *
 * Time Complexity: Same as basic per attempt; repeated up to K times → O(K * V^2).
 */
void runSpillingRegisterAllocation() {
    cout << "  [Spilling] Running register allocation with web spilling...\n";
    cout << "  (TODO: implement spilling heuristic)\n";
}

/**
 * @brief Runs register allocation with web splitting.
 *
 * If the basic algorithm fails, selects up to K webs to split into
 * sub-webs (K = config.algorithmParam) and retries colouring.
 *
 * Time Complexity: O(K * V^2) in the worst case.
 */
void runSplittingRegisterAllocation() {
    cout << "  [Splitting] Running register allocation with web splitting...\n";
    cout << "  (TODO: implement splitting heuristic)\n";
}

/**
 * @brief Runs a custom register allocation strategy.
 *
 * Free to use any approach as long as interfering webs are never
 * assigned the same register.
 */
void runOwnRegisterAllocation() {
    cout << "  [Free] Running custom register allocation...\n";
    cout << "  (TODO: implement custom strategy)\n";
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