#include "RegisterAllocator.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stack>
#include <set>
#include <algorithm>

// ─── constructor ──────────────────────────────────────────────────────────────

RegisterAllocator::RegisterAllocator(const std::vector<Web> &webs, const RegisterConfig &config)
    : webs(webs), config(config) {}

// ─── buildInterferenceGraph ───────────────────────────────────────────────────

void RegisterAllocator::buildInterferenceGraph() {
    graph.clear();
    // Add one vertex per web (keyed by web ID)
    for (auto &w : webs)
        graph.addVertex(w.getId());

    // Add bidirectional edges for interfering pairs
    for (size_t i = 0; i < webs.size(); ++i) {
        for (size_t j = i + 1; j < webs.size(); ++j) {
            if (webs[i].interferesWith(webs[j])) {
                graph.addBidirectionalEdge(webs[i].getId(), webs[j].getId(), 1.0);
            }
        }
    }
}

// ─── allocate (basic greedy coloring) ────────────────────────────────────────

AllocationResult RegisterAllocator::allocate() {
    int N = config.numRegisters;
    int W = (int)webs.size();

    AllocationResult result;
    result.feasible      = true;
    result.registersUsed = 0;
    for (auto &w : webs) result.webToRegister[w.getId()] = -1;

    if (W == 0) return result;

    // ── Work on a copy of the adjacency as degree maps ───────────────────────
    // active[webId] = true if node is still "in" the graph
    std::map<int, bool> active;
    for (auto &w : webs) active[w.getId()] = true;

    // Compute current degree of each web (only counting active neighbours)
    auto degree = [&](int webId) -> int {
        auto *v = graph.findVertex(webId);
        if (!v) return 0;
        int d = 0;
        for (auto *e : v->getAdj())
            if (active[e->getDest()->getInfo()]) ++d;
        return d;
    };

    std::stack<int> colorStack;       // web IDs pushed in removal order
    std::vector<int> spilled;         // web IDs chosen for spilling

    // ── Phase 1: Simplification ───────────────────────────────────────────────
    bool progress = true;
    while (progress) {
        progress = false;
        // Try to remove every node with degree < N
        bool removed = true;
        while (removed) {
            removed = false;
            for (auto &w : webs) {
                int id = w.getId();
                if (!active[id]) continue;
                if (degree(id) < N) {
                    colorStack.push(id);
                    active[id] = false;
                    removed    = true;
                    progress   = true;
                }
            }
        }

        // If nodes remain and none had degree < N, spill the highest-degree node
        int remaining = 0;
        for (auto &[id, a] : active) if (a) ++remaining;
        if (remaining > 0) {
            // Choose node with highest degree as spill candidate
            int spillId = -1, maxDeg = -1;
            for (auto &w : webs) {
                int id = w.getId();
                if (!active[id]) continue;
                int d = degree(id);
                if (d > maxDeg) { maxDeg = d; spillId = id; }
            }
            if (spillId != -1) {
                spilled.push_back(spillId);
                active[spillId] = false;
                progress = true;
            }
        }
    }

    // ── Phase 2: Coloring ─────────────────────────────────────────────────────
    // Re-enable all non-spilled nodes; pop stack and assign colors
    for (auto &[id, a] : active) a = false; // reset (spilled stay false)
    for (int id : spilled) active[id] = false;

    while (!colorStack.empty()) {
        int id = colorStack.top(); colorStack.pop();
        active[id] = true;

        // Collect colors used by active neighbors
        std::set<int> usedColors;
        auto *v = graph.findVertex(id);
        if (v) {
            for (auto *e : v->getAdj()) {
                int nid = e->getDest()->getInfo();
                if (active[nid] && result.webToRegister[nid] >= 0)
                    usedColors.insert(result.webToRegister[nid]);
            }
        }

        // Assign lowest available color in [0, N)
        int color = -1;
        for (int c = 0; c < N; ++c) {
            if (!usedColors.count(c)) { color = c; break; }
        }

        if (color == -1) {
            // Should not happen if simplification was correct; treat as spill
            spilled.push_back(id);
            result.feasible = false;
        } else {
            result.webToRegister[id] = color;
            result.registersUsed = std::max(result.registersUsed, color + 1);
        }
    }

    // Mark spilled webs
    for (int id : spilled) {
        result.webToRegister[id] = -1;
        result.feasible = false;
    }

    if (!result.feasible)
        result.registersUsed = 0;

    return result;
}

// ─── getWebs / getGraph ───────────────────────────────────────────────────────

const std::vector<Web> &RegisterAllocator::getWebs() const { return webs; }
const Graph<int> &RegisterAllocator::getGraph() const { return graph; }

// ─── printGraph ───────────────────────────────────────────────────────────────

void RegisterAllocator::printGraph() const {
    std::cout << "\n  Interference Graph (adjacency list):\n";
    for (auto &w : webs) {
        auto *v = graph.findVertex(w.getId());
        std::cout << "  web" << w.getId() << " (" << w.getVarName() << ")";
        if (v) {
            std::cout << " -- interferes with: ";
            bool first = true;
            for (auto *e : v->getAdj()) {
                if (!first) std::cout << ", ";
                std::cout << "web" << e->getDest()->getInfo();
                first = false;
            }
        }
        std::cout << "\n";
    }
}

// ─── printResult ─────────────────────────────────────────────────────────────

void RegisterAllocator::printResult(const AllocationResult &result) const {
    std::cout << "\n  ══════════════════════════════════════\n";
    if (!result.feasible)
        std::cout << "  WARNING: Allocation infeasible with "
                  << config.numRegisters << " register(s).\n";

    std::cout << "  Webs (" << webs.size() << " total):\n";
    for (auto &w : webs) {
        std::cout << "    web" << w.getId()
                  << " [" << w.getVarName() << "]: " << w.toString() << "\n";
    }

    std::cout << "\n  Register Assignment:\n";
    if (!result.feasible) {
        for (auto &w : webs)
            std::cout << "    M  <- web" << w.getId() << "\n";
    } else {
        // Group webs by register
        std::map<int, std::vector<int>> regToWebs;
        for (auto &[wid, reg] : result.webToRegister)
            regToWebs[reg].push_back(wid);
        for (auto &[reg, wids] : regToWebs) {
            for (int wid : wids)
                std::cout << "    r" << reg << " <- web" << wid << "\n";
        }
        std::cout << "\n  Registers used: " << result.registersUsed
                  << " / " << config.numRegisters << "\n";
    }
    std::cout << "  ══════════════════════════════════════\n";
}

// ─── writeOutput ─────────────────────────────────────────────────────────────

void RegisterAllocator::writeOutput(const AllocationResult &result,
                                    const std::string &filename) const {
    std::ofstream out(filename);
    if (!out.is_open())
        throw std::runtime_error("Cannot open output file: " + filename);

    out << "# Total number of webs followed by the listing of the program points of each one\n";
    out << "# program points in each web are sorted in ascending order\n";
    out << "webs: " << webs.size() << "\n";
    for (auto &w : webs)
        out << "web" << w.getId() << ": " << w.toString() << "\n";

    out << "# Total number of registers used, followed by assignment to webs\n";
    if (!result.feasible) {
        out << "registers: 0\n";
        for (auto &w : webs)
            out << "M: web" << w.getId() << "\n";
    } else {
        out << "registers: " << result.registersUsed << "\n";
        // Collect and sort for deterministic output
        std::map<int, std::vector<int>> regToWebs;
        for (auto &[wid, reg] : result.webToRegister)
            regToWebs[reg].push_back(wid);
        for (auto &[reg, wids] : regToWebs) {
            for (int wid : wids)
                out << "r" << reg << ": web" << wid << "\n";
        }
    }
}
