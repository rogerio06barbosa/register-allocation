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
};

class RegisterAllocator {
    vector<Variable> variables;
    vector<Web> webs;
    CompilerConfig config;
    Graph<Web> interferenceGraph;

public:
    RegisterAllocator();

    void loadData(const vector<Variable>& vars, const CompilerConfig& cfg);
    void buildWebs();
    void buildInterferenceGraph();

    void runBasicRegisterAllocation();
    void runSpillingRegisterAllocation();
    void runSplittingRegisterAllocation();
    void runOwnRegisterAllocation();

    void writeOutput(const string& outputFile);

    const vector<Web>& getWebs() const { return webs; }
    const Graph<Web>& getInterferenceGraph() const { return interferenceGraph; }
};

#endif //DA2026_PRJ2_T07_G01_REGISTERALLOCATION_H