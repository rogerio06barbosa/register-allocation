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


/**
 * @brief Checks whether two webs interfere (share at least one live program
 *        point), respecting the "def at same line as last use" non-interference
 *        rule from the project specification.
 *
 * Two webs do NOT interfere when one merely ends (use/-) at the exact line
 * where the other begins (def/+), because the new value is written before the
 * old one is consumed.
 *
 * @param a  First web.
 * @param b  Second web.
 * @return   True if the webs interfere and cannot share a register.
 * Time Complexity: O(min(|a.lines|, |b.lines|))
 */
static bool websInterfere(const Web& a, const Web& b) { //helper function
    for (int line : a.lr.lines) {
        if (b.lr.lines.count(line)) {
            bool aEndsHere   = a.lr.endLive   && (line == *a.lr.lines.rbegin());
            bool bStartsHere = b.lr.beginLive && (line == *b.lr.lines.begin());
            if (aEndsHere && bStartsHere) continue;

            bool bEndsHere   = b.lr.endLive   && (line == *b.lr.lines.rbegin());
            bool aStartsHere = a.lr.beginLive && (line == *a.lr.lines.begin());
            if (bEndsHere && aStartsHere) continue;

            return true;
        }
    }
    return false;
}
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

    vector<Web> active = webs;
    int nextId = webs.size();

    int splitCount = 0;
    bool success = false;

    while (true) {
        InterferenceGraph ig(active);
        ig.build();

        int result = greedyGraphColoringAlgorithm(&ig.getGraph(), N);

        ig.createResults();

        for (auto& w : active) {
            Vertex<Web>* v = ig.getGraph().findVertex(w);
            if (v) w.assignedRegister = v->getColor();
        }

        if (result != -1 && result <= N) {
            success = true;
            webs = active;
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

                if (websInterfere(active[i], active[j]))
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

        Web hi = original;
        hi.id = nextId++;
        hi.lr.lines.clear();

        for (int i = half; i < lines.size(); i++)
            hi.lr.lines.insert(lines[i]);

        active.erase(active.begin() + bestIdx);

        active.push_back(lo);
        active.push_back(hi);

        splitCount++;
    }

    if (!success) {
        cerr << "Splitting allocation failed.\n";
        webs = active;
    }
}


void RegisterAllocator::runOwnRegisterAllocation() {
    cout << "  [Free] Running custom register allocation...\n";
    cout << "  (TODO: implement custom strategy)\n";
}

void RegisterAllocator::writeOutput(const string& outputFile) {
    filesystem::create_directories(filesystem::path(outputFile).parent_path());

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
