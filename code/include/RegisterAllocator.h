//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_REGISTERALLOCATOR_H
#define DA2026_PRJ2_T07_G01_REGISTERALLOCATOR_H

#include "InterferenceGraph.h"

#include <string>

using namespace std;

struct ProgramConfig {
    int numRegisters;
    string algorithm;
    int algorithmParam;

    ProgramConfig() : numRegisters(0), algorithmParam(0) {}
};

void runBasicRegisterAllocation();
void runSpillingRegisterAllocation();
void runSplittingRegisterAllocation();
void runOwnRegisterAllocation();

#endif //DA2026_PRJ2_T07_G01_REGISTERALLOCATION_H

/*
#include "data_structures/Graph.h"
#include <string>
#include <vector>
#include <set>
#include <map>

struct Web {
    int id;
    string originalVariable;
    set<int> allLines;

    Web() : id(-1) {}
    Web(int webId, const string& varName) : id(webId), originalVariable(varName) {}
};



class RegisterAllocator {
private:
    vector<Variable> variables;
    vector<Web> webs;
    ProgramConfig config;
    Graph<int> interferenceGraph;
    map<int, int> webToRegister;

public:
    RegisterAllocator();

    void loadData(const vector<Variable>& vars, const ProgramConfig& cfg);

    void buildWebs();

    void buildInterferenceGraph();

    bool allocateRegisters();


    void writeOutput(const string& outputFile);


    const vector<Web>& getWebs() const { return webs; }
    const Graph<int>& getInterferenceGraph() const { return interferenceGraph; }
};

#endif // DA2026_PRJ2_T07_G01_REGISTERALLOCATOR_H
*/