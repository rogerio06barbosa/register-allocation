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
#include <map>

using namespace std;

RegisterAllocator::RegisterAllocator() {}

void RegisterAllocator::handleAllocationFailure(const string &message) {
    cout << "  [Warning] " << message << endl;
    config.numRegisters = 0;
    for (auto& web : ig.getWebs()) {
        web.assignedRegister = -1;
    }
}

int RegisterAllocator::findWebToSplit(const vector<Web>& active) {
    int bestIdx = -1;
    int bestDegree = -1;
    int targetId = -1;

    for (auto v : ig.getGraph().getVertexSet()) {
        if (v == nullptr || v->getColor() == -2) continue;

        const Web& currentWeb = v->getInfo();
        if (currentWeb.lr.lines.size() < 2) continue;

        int degree = v->getAdj().size();

        if (degree > bestDegree) {
            bestDegree = degree;
            targetId = currentWeb.id;
        }
    }

    if (targetId != -1) {
        for (int i = 0; i < active.size(); i++) {
            if (active[i].id == targetId) {
                bestIdx = i;
                break;
            }
        }
    }

    return bestIdx;
}

void RegisterAllocator::splitWeb(const Web& original, Web& lo, Web& hi, int& nextId) {
    vector<int> lines(original.lr.lines.begin(), original.lr.lines.end());
    int half = lines.size() / 2;

    lo = original;
    lo.lr.lines.clear();
    for (int i = 0; i < half; i++) lo.lr.lines.insert(lines[i]);
    lo.lr.beginLive = original.lr.beginLive;
    lo.lr.endLive = -1;

    hi = original;
    hi.id = nextId++;
    hi.lr.lines.clear();
    for (int i = half; i < lines.size(); i++) hi.lr.lines.insert(lines[i]);
    hi.lr.beginLive = -1;
    hi.lr.endLive = original.lr.endLive;
}

Vertex<Web>* RegisterAllocator::selectMaxDSaturVertex() {
    Vertex<Web>* bestNode = nullptr;
    int maxSatDegree = -1;
    int maxDegree = -1;

    for (auto v : ig.getGraph().getVertexSet()) {
        if (v->getColor() != -1) continue;

        std::set<int> neighborColors;
        for (auto e : v->getAdj()) {
            auto w = e->getDest();
            if (w != nullptr && w->getColor() >= 0) {
                neighborColors.insert(w->getColor());
            }
        }

        int satDegree = neighborColors.size();
        int activeDegree = getActualActiveDegree(v);

        if (satDegree > maxSatDegree ||
           (satDegree == maxSatDegree && activeDegree > maxDegree)) {
            maxSatDegree = satDegree;
            maxDegree = activeDegree;
            bestNode = v;
           }
    }
    return bestNode;
}

void RegisterAllocator::applyDSaturSpillingHeuristic(Vertex<Web>* node) {
    Vertex<Web>* toSpill = node;
    double minCost = (double)node->getInfo().lr.lines.size() / (node->getAdj().size() + 1.0);

    for (auto e : node->getAdj()) {
        if (e == nullptr) continue;
        auto w = e->getDest();

        if (w != nullptr && w->getColor() >= 0) {
            double cost = (double)w->getInfo().lr.lines.size() / (w->getAdj().size() + 1.0);
            if (cost < minCost) {
                minCost = cost;
                toSpill = w;
            }
        }
    }

    toSpill->setColor(-2);
}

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
        handleAllocationFailure("Assignment to the provided number of registers was not possible.");
    } else {
        ig.updateAssignedRegisters();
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
        handleAllocationFailure("Spilling allocation failed. Provided K limit was not enough.");
    } else {
        ig.updateAssignedRegisters();
        config.numRegisters = numColorsUsed;
    }
}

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

        ig.updateAssignedRegisters();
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

        int bestIdx = findWebToSplit(active);

        if (bestIdx == -1) {
            cerr << "No splittable web found.\n";
            break;
        }

        Web lo, hi;
        splitWeb(active[bestIdx], lo, hi, nextId);

        active.erase(active.begin() + bestIdx);
        active.push_back(lo);
        active.push_back(hi);

        splitCount++;
    }

    if (!success) {
        handleAllocationFailure("Splitting allocation failed. Budget exhausted.");
        ig.getWebs() = active;
    } else {
        config.numRegisters = N;
    }
}

void RegisterAllocator::runFreeRegisterAllocation() {
    for (auto& web : ig.getWebs()) {
        web.assignedRegister = -1;
    }

    ig.build();

    int N = config.numRegisters;
    int minColorUsed = -1;

    for (auto v : ig.getGraph().getVertexSet()) {
        v->setColor(-1);
        v->setRemoved(false);
    }

    while (true) {
        Vertex<Web>* bestNode = selectMaxDSaturVertex();

        if (bestNode == nullptr) break;

        int assignedReg = findAvailableColor(bestNode, N);

        if (assignedReg != -1) {
            bestNode->setColor(assignedReg);
            if (assignedReg > minColorUsed) minColorUsed = assignedReg;
        }
        else {
            applyDSaturSpillingHeuristic(bestNode);
        }
    }

    ig.updateAssignedRegisters();

    if (minColorUsed != -1) {
        config.numRegisters = minColorUsed + 1;
    }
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
