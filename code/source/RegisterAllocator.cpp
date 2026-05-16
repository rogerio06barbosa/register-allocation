/**
 * @file RegisterAllocator.cpp
 * @brief Stub implementations for register allocation algorithm runners.
 *
 * Each function is called from main.cpp after loading input data.
 * The actual interference-graph construction and graph-coloring logic
 * will be implemented in InterferenceGraph and GraphColoring modules.
 */

#include "../include/RegisterAllocator.h"
#include "../include/InterferenceGraph.h"
#include "../include/algorithms/GraphColoring.h"

#include <fstream>

using namespace std;

RegisterAllocator::RegisterAllocator() {};

void RegisterAllocator::loadData(const vector<Variable>& vars, const CompilerConfig& cfg) {
    this->variables = vars;
    this->config = cfg;
}

void RegisterAllocator::buildWebs() {
    webs.clear();
    int webCounter = 0;

    for (const auto& var : variables) {
        for (const auto& range : var.liveRanges) {
            Web newWeb;
            newWeb.id = webCounter++;
            newWeb.var = var;
            newWeb.lr = range;
            for (int line : range.lines) {
                newWeb.lr.lines.insert(line);
            }
            webs.push_back(newWeb);
        }
    }
    cout << "Built " << webs.size() << " webs from " << variables.size() << " variables." << endl;
}

void RegisterAllocator::runBasicRegisterAllocation() {
    cout << "  [Basic] Running basic register allocation...\n";
    cout << "  (TODO: implement interference graph + greedy graph colouring)\n";

    InterferenceGraph ig(webs);
    ig.build();

    int numColorsUsed = greedyGraphColoringAlgorithm(&ig.getGraph(), config.numRegisters);

    if (numColorsUsed > config.numRegisters) {
        cout << "  [Warning] Allocation failed! Needs " << numColorsUsed
             << " registers, but only " << config.numRegisters << " are available. (Spilling required)\n";
    } else {
        cout << "  [Success] Graph colored successfully using " << numColorsUsed << " registers.\n";
    }

    ig.createResults();
}

void RegisterAllocator::runSpillingRegisterAllocation() {
    cout << "  [Spilling] Running register allocation with web spilling...\n";
    cout << "  (TODO: implement spilling heuristic)\n";
}

void RegisterAllocator::runSplittingRegisterAllocation() {
    cout << "  [Splitting] Running register allocation with web splitting...\n";
    cout << "  (TODO: implement splitting heuristic)\n";
}

void RegisterAllocator::runOwnRegisterAllocation() {
    cout << "  [Free] Running custom register allocation...\n";
    cout << "  (TODO: implement custom strategy)\n";
}

void RegisterAllocator::writeOutput(const string& outputFile) {
    ofstream fs(outputFile);
    if (!fs.is_open()) {
        cerr << "\nOpen file error" << endl;
        return;
    }

    fs << "# Total number of webs followed by the listing of the program points of each one" << endl;
    fs << "# program points in each web are sorted in ascending order" << endl;
    fs << "webs: " << webs.size() << endl;
    for (auto web : webs) {
        fs << "web" << web.id << ": ";

        size_t count = 0;
        for (int lineNum : web.lr.lines) {
            fs << lineNum;
            if (++count < web.lr.lines.size()) {
                fs << ", ";
            }
        }

        fs << endl;
    }

    fs << "# Total number of registers used, followed by assignment to webs" << endl;
    fs << "registers: " << config.numRegisters << endl;
    for (auto web : webs) {
        if (web.assignedRegister == -1)
            fs << "M: web" << web.id << endl;
        else
            fs << "r" << web.assignedRegister << ": web" << web.id << endl;
    }

    fs.close();
}

const vector<Web>& RegisterAllocator::getWebs() const { return webs; }
const Graph<Web>& RegisterAllocator::getInterferenceGraph() const { return interferenceGraph; }
