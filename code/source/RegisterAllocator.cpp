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
    ig.getWebs().clear();
    int webCounter = 0;

    for (const auto& var : variables) {
        for (const auto& range : var.liveRanges) {
            Web newWeb;
            newWeb.id = webCounter++;
            newWeb.var = var;
            newWeb.lr = range;

            newWeb.lr.beginLive = range.beginLive;
            newWeb.lr.endLive = range.endLive;

            for (int line : range.lines) {
                newWeb.lr.lines.insert(line);
            }
            ig.getWebs().push_back(newWeb);
        }
    }
    cout << "Built " << ig.getWebs().size() << " webs from " << variables.size() << " variables." << endl;
}

void RegisterAllocator::runBasicRegisterAllocation() {
    for (auto& web : ig.getWebs())
        web.assignedRegister = -1;

    ig.build();

    int numColorsUsed = greedyGraphColoringAlgorithm(&ig.getGraph(), config.numRegisters);

    if (numColorsUsed == -1) {
        cout << "  [Warning] Assignment to the provided number of registers was not possible.\n";
        config.numRegisters = 0;
        for (auto& web : ig.getWebs()) {
            web.assignedRegister = -1;
        }
    } else {
        ig.createResults();
        config.numRegisters = numColorsUsed;
    }
}

void RegisterAllocator::runSpillingRegisterAllocation() {
    int k = config.algorithmParam;

    for (auto& web : ig.getWebs()) {
        web.assignedRegister = -1;
    }

    ig.build();

    int numColorsUsed = spillingGraphColoringAlgorithm(&ig.getGraph(), config.numRegisters, k);

    if (numColorsUsed == -1) {
        cout << "  [Warning] Spilling allocation failed. Provided K limit was not enough.\n";
        config.numRegisters = 0;
        for (auto& web : ig.getWebs()) {
            web.assignedRegister = -1;
        }
    } else {
        ig.createResults();
        config.numRegisters = numColorsUsed;
    }
}

void RegisterAllocator::runSplittingRegisterAllocation() {


}

void RegisterAllocator::runOwnRegisterAllocation() {


}

void RegisterAllocator::writeOutput(const string& outputFile) {
    ofstream fs(outputFile);
    if (!fs.is_open()) {
        cerr << "\nOpen file error" << endl;
        return;
    }

    fs << "# Total number of webs followed by the listing of the program points of each one" << endl;
    fs << "# program points in each web are sorted in ascending order" << endl;
    fs << "webs: " << ig.getWebs().size() << endl;
    for (auto web : ig.getWebs()) {
        fs << "web" << web.id << ": ";

        size_t count = 0;
        for (int lineNum : web.lr.lines) {
            fs << lineNum;

            if (lineNum == web.lr.beginLive) {
                fs << "+";
            }

            if (lineNum == web.lr.endLive) {
                fs << "-";
            }

            if (++count < web.lr.lines.size()) {
                fs << ", ";
            }
        }

        fs << endl;
    }

    fs << "# Total number of registers used, followed by assignment to webs" << endl;
    fs << "registers: " << config.numRegisters << endl;
    for (auto web : ig.getWebs()) {
        if (web.assignedRegister == -1)
            fs << "M: web" << web.id << endl;
        else
            fs << "r" << web.assignedRegister << ": web" << web.id << endl;
    }

    fs.close();
}

const InterferenceGraph& RegisterAllocator::getInterferenceGraph() const { return ig; }
