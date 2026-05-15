//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_REGISTERALLOCATOR_H
#define DA2026_PRJ2_T07_G01_REGISTERALLOCATOR_H

#include "data_structures/Graph.h"

#include <string>
#include <vector>
#include <set>

using namespace std;

struct CompilerConfig {
    int numRegisters;
    string algorithm;
    int algorithmParam;
};

struct LiveRange {
    set<int> lines;
    bool beginLive = false;
    bool endLive = false;
};

struct Variable {
    string name;
    vector<LiveRange> liveRanges;
};

struct Web {
    int id;
    Variable var;
    LiveRange lr;
    int assignedRegister = -1;

    Web() : id(-1) {}

    bool operator<(const Web& other) const { return this->id < other.id; }
    bool operator==(const Web& other) const { return this->id == other.id; }
};

class RegisterAllocator {
    vector<Variable> variables;
    vector<Web> webs;
    CompilerConfig config;
    Graph<Web> interferenceGraph;

public:
    RegisterAllocator();

    void loadData(const vector<Variable>& vars, const CompilerConfig& cfg);

    /**
    * TASK: Build Webs
    * Logic: For each variable, its live ranges are already "fused" by the parser.
    * Each fused LiveRange represents one "Web" (a candidate for a register).
    */
    void buildWebs();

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
    void runBasicRegisterAllocation();

    /**
    * @brief Runs register allocation with web spilling.
    *
    * If the basic algorithm fails, selects up to K webs to spill to memory
    * (K = config.algorithmParam) and retries colouring on the reduced graph.
    *
    * Time Complexity: Same as basic per attempt; repeated up to K times → O(K * V^2).
    */
    void runSpillingRegisterAllocation();

    /**
     * @brief Runs register allocation with web splitting.
     *
     * If the basic algorithm fails, selects up to K webs to split into
     * sub-webs (K = config.algorithmParam) and retries colouring.
     *
     * Time Complexity: O(K * V^2) in the worst case.
    */
    void runSplittingRegisterAllocation();

    /**
     * @brief Runs a custom register allocation strategy.
     *
     * Free to use any approach as long as interfering webs are never
     * assigned the same register.
    */
    void runOwnRegisterAllocation();

    void writeOutput(const string& outputFile);

    const vector<Web>& getWebs() const;
    const Graph<Web>& getInterferenceGraph() const;
};

#endif //DA2026_PRJ2_T07_G01_REGISTERALLOCATION_H