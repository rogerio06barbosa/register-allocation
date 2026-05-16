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
#include <filesystem>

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
        vector<Web> varWebs;

        for (const auto& range : var.liveRanges) {
            Web newWeb;
            newWeb.var = var;
            newWeb.lr = range;
            for (int line : range.lines) {
                newWeb.lr.lines.insert(line);
            }
            varWebs.push_back(newWeb);
        }

        bool changed = true;
        while (changed) {
            changed = false;
            for (size_t i = 0; i < varWebs.size(); i++) {
                for (size_t j = i + 1; j < varWebs.size(); j++) {
                    bool shareLine = false;

                    for (int l : varWebs[j].lr.lines) {
                        if (varWebs[i].lr.lines.count(l)) {
                            shareLine = true;
                            break;
                        }
                    }

                    if (shareLine) {
                        for (int l : varWebs[j].lr.lines) {
                            varWebs[i].lr.lines.insert(l);
                        }

                        if (varWebs[j].lr.beginLive > 0) varWebs[i].lr.beginLive = varWebs[j].lr.beginLive;
                        if (varWebs[j].lr.endLive > 0)   varWebs[i].lr.endLive = varWebs[j].lr.endLive;

                        varWebs.erase(varWebs.begin() + j);
                        changed = true;
                        break;
                    }
                }
                if (changed) break;
            }
        }

        for (auto& w : varWebs) {
            w.id = webCounter++;
            ig.getWebs().push_back(w);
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

/**
 * @brief Register allocation with iterative web splitting (T2.3).
 *
 * Strategy:
 *   1. Attempt greedy graph colouring with N registers.
 *   2. If colouring fails, choose the splittable web with the
 *      highest interference degree.
 *   3. Split that web near its median live-range line into two
 *      smaller webs (lo, hi).
 *   4. Replace the original web with the two halves and retry.
 *   5. Repeat until colouring succeeds or the split budget K
 *      is exhausted.
 *
 * Rationale:
 *   Splitting high-interference webs tends to reduce the
 *   chromatic pressure of the interference graph, increasing
 *   the likelihood of successful colouring with the available
 *   registers.
 *
 * Time Complexity: O(K · (V² + V·E))
 */
void RegisterAllocator::runSplittingRegisterAllocation() {
    int N = config.numRegisters;
    int maxSplits = config.algorithmParam;

    vector<Web> active = ig.getWebs();
    int nextId = ig.getWebs().size();

    int splitCount = 0;
    bool success = false;

    while (true) {
        ig.getWebs() = active;
        ig.build();

        int result = greedyGraphColoringAlgorithm(&ig.getGraph(), N);

        ig.createResults();
        active = ig.getWebs();

        for (auto& w : active) {
            Vertex<Web>* v = ig.getGraph().findVertex(w);
            if (v) w.assignedRegister = v->getColor();
        }

        if (result != -1 && result <= N) {
            success = true;
            break;
        }

        if (splitCount >= maxSplits) break;

        int bestIdx = -1;
        int bestDegree = -1;

        for (int i = 0; i < active.size(); i++) {

            if (active[i].lr.lines.size() < 2)
                continue;

            int degree = 0;

            for (int j = 0; j < active.size(); j++) {

                if (i == j) continue;

                if (ig.checkWebsInterfere(active[i], active[j]))
                    degree++;
            }

            if (degree > bestDegree) {
                bestDegree = degree;
                bestIdx = i;
            }
        }

        if (bestIdx == -1) {
            cerr << "No splittable web found.\n";
            break;
        }

        Web original = active[bestIdx];

        vector<int> lines(
            original.lr.lines.begin(),
            original.lr.lines.end()
        );

        int half = lines.size() / 2;

        Web lo = original;
        lo.lr.lines.clear();

        for (int i = 0; i < half; i++)
            lo.lr.lines.insert(lines[i]);

        lo.lr.beginLive = *lo.lr.lines.begin();
        lo.lr.endLive = *lo.lr.lines.rbegin();

        Web hi = original;
        hi.id = nextId++;
        hi.lr.lines.clear();

        for (int i = half; i < lines.size(); i++)
            hi.lr.lines.insert(lines[i]);

        hi.lr.beginLive = *hi.lr.lines.begin();
        hi.lr.endLive = *hi.lr.lines.rbegin();

        active.erase(active.begin() + bestIdx);

        active.push_back(lo);
        active.push_back(hi);

        splitCount++;
    }

    if (!success) {
        cerr << "Splitting allocation failed.\n";
        ig.getWebs() = active;
    }
}


void RegisterAllocator::runFreeRegisterAllocation() {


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
