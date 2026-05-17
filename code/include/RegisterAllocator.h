//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_REGISTERALLOCATOR_H
#define DA2026_PRJ2_T07_G01_REGISTERALLOCATOR_H

#include "data_structures/Graph.h"
#include "InterferenceGraph.h"

#include <string>
#include <vector>
#include <set>

using namespace std;

/**
 * @brief Holds the compiler configuration for register allocation.
 */
struct CompilerConfig {
    int numRegisters;     ///< Number of available hardware registers.
    string algorithm;     ///< Algorithm to use ("basic", "spilling", "splitting", "free").
    int algorithmParam;   ///< Parameter K used by spilling/splitting algorithms.
};


/**
 * @brief Represents the live range of a variable across a set of instruction lines.
 */
struct LiveRange {
    set<int> lines;       ///< Set of instruction line numbers where the variable is live.
    int beginLive = -1;   ///< First instruction line where the variable is live.
    int endLive = -1;     ///< Last instruction line where the variable is live.
};

/**
 * @brief Represents a source-level variable and all its associated live ranges.
 */
struct Variable {
    string name;                    ///< Name of the variable as it appears in the source.
    vector<LiveRange> liveRanges;  ///< List of disjoint live ranges for this variable.
};

/**
 * @brief Represents a web — a variable paired with one of its live ranges, used as a graph node.
 */
struct Web {
    int id;                        ///< Unique identifier for this web.
    Variable var;                  ///< The variable this web belongs to.
    LiveRange lr;                  ///< The specific live range that defines this web.
    int assignedRegister = -1;     ///< Register assigned after coloring (-1 = unassigned, -2 = spilled).

    Web() : id(-1) {}

    bool operator<(const Web& other) const { return this->id < other.id; }
    bool operator==(const Web& other) const { return this->id == other.id; }
};

/**
 * @brief Orchestrates the full register allocation pipeline using graph coloring.
 */
class RegisterAllocator {
    vector<Variable> variables;
    CompilerConfig config;
    InterferenceGraph ig;

    /**
     * @brief Finds the best candidate web to split.
     * * Iterates through the active webs to find the one with the highest interference
     * degree that spans more than one instruction line.
     * * @param active The current vector of active webs.
     * @return The index of the best web to split, or -1 if no candidate is found.
     */
    int findWebToSplit(const vector<Web>& active);

    /**
     * @brief Splits a given web into two separate sequential webs.
     * * Divides the live range of the original web roughly in half, creating two new
     * independent webs to reduce overall interference.
     * * @param original The original Web to be split.
     * @param lo Reference to store the first half of the split Web.
     * @param hi Reference to store the second half of the split Web.
     * @param nextId Reference to an ID counter to assign a unique ID to the new Web.
     */
    void splitWeb(const Web& original, Web& lo, Web& hi, int& nextId);

    /**
    * @brief Selects the uncolored vertex with the highest saturation degree (DSatur heuristic).
    * @return Pointer to the selected vertex, or nullptr if none is found.
    */
    Vertex<Web>* selectMaxDSaturVertex();

    /**
    * @brief Applies the DSatur spilling heuristic to a given vertex.
    * * Marks the vertex as spilled (-2) when no valid color can be assigned.
    * @param node Pointer to the vertex to evaluate for spilling.
    */
    void applyDSaturSpillingHeuristic(Vertex<Web>* node);

    /**
     * @brief Handles allocation failures gracefully.
     * * Outputs a warning message and resets register assignments to -1, ensuring
     * the system remains stable even if a coloring cannot be found.
     * * @param message The warning message to display.
     */
    void handleAllocationFailure(const string &message);

public:
    /**
     * @brief Default constructor for RegisterAllocator.
     */
    RegisterAllocator();

    /**
     * @brief Loads variable data and configuration settings into the allocator.
     * * @param vars The vector of parsed variables and their live ranges.
     * @param cfg The configuration settings (registers, algorithm type, k value).
     */
    void loadData(const vector<Variable>& vars, const CompilerConfig& cfg);

    /**
     * @brief Constructs webs based on the provided variable live ranges.
     * * Combines connected/overlapping live ranges of the same variable into
     * cohesive Webs, assigning unique IDs for graph construction.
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
    *  Heurística de Custo: Custo = (Tamanho do Live Range) / (Grau do Nó + 1)
    *   Vamos avaliar quem é "mais barato" atirar para a memória:
     *       o próprio bestNode ou um dos seus vizinhos que já está a ocupar os registos!
    */
    void runFreeRegisterAllocation();

    /**
     * @brief Writes the final allocation results to a specified text file.
     * * Formats the output according to the project specifications, listing webs,
     * their instruction ranges, and the final register mapping.
     * * @param outputFile The file path where the results will be saved.
     */
    void writeOutput(const string& outputFile);

    /**
     * @brief Retrieves the constructed interference graph.
     * @return A constant reference to the underlying InterferenceGraph.
     */
    const InterferenceGraph& getInterferenceGraph() const;
};

#endif //DA2026_PRJ2_T07_G01_REGISTERALLOCATOR_H