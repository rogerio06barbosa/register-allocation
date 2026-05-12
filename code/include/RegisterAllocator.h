#ifndef REGISTER_ALLOCATOR_H
#define REGISTER_ALLOCATOR_H

#include "Web.h"
#include "Parser.h"
#include "../include/Graph.h"
#include <vector>
#include <string>
#include <map>

/**
 * @brief Holds the result of a register allocation attempt.
 */
struct AllocationResult {
    bool feasible;                          ///< True if all webs were assigned a register.
    int registersUsed;                      ///< Number of distinct registers actually used.
    std::map<int, int> webToRegister;       ///< Maps web ID → register index (-1 = spilled to memory).
};

/**
 * @brief Builds the web interference graph and performs register allocation
 *        using the greedy graph-coloring algorithm described in the project spec.
 *
 * The interference graph uses the provided Graph<int> template where each vertex
 * stores the web ID.  Edges are undirected (added bidirectionally) and represent
 * interference between two webs.
 */
class RegisterAllocator {
public:
    /**
     * @brief Constructs the allocator with the parsed webs and register configuration.
     * @param webs   The live webs derived from the input ranges file.
     * @param config The register configuration (number of registers, algorithm).
     */
    RegisterAllocator(const std::vector<Web> &webs, const RegisterConfig &config);

    /**
     * @brief Builds the interference graph.
     *
     * For every pair of webs (i, j) checks whether they interfere; if so, adds
     * a bidirectional edge between their nodes in the graph.
     *
     * Time complexity: O(W² * P) where W = number of webs, P = avg points per web.
     */
    void buildInterferenceGraph();

    /**
     * @brief Runs the basic greedy graph-coloring register allocation.
     *
     * Implements the algorithm from Figure 9 of the project description:
     * 1. Repeatedly remove nodes with degree < N onto a stack.
     * 2. If all remaining nodes have degree >= N, spill one (mark as memory).
     * 3. Pop nodes from the stack and assign the lowest available color.
     *
     * Time complexity: O(W² * N) in the worst case.
     *
     * @return An AllocationResult with the coloring/spilling decisions.
     */
    AllocationResult allocate();

    /** @brief Returns the webs used by this allocator. */
    const std::vector<Web> &getWebs() const;

    /** @brief Returns the interference graph. */
    const Graph<int> &getGraph() const;

    /**
     * @brief Writes the allocation result to a text file in the specified format.
     * @param result   The allocation result to serialize.
     * @param filename Path of the output file.
     * @throws std::runtime_error if the file cannot be opened.
     */
    void writeOutput(const AllocationResult &result, const std::string &filename) const;

    /**
     * @brief Prints a human-readable summary of the allocation to stdout.
     * @param result The allocation result to display.
     */
    void printResult(const AllocationResult &result) const;

    /**
     * @brief Prints the interference graph to stdout (adjacency list).
     */
    void printGraph() const;

private:
    std::vector<Web> webs;    ///< All live webs.
    RegisterConfig config;    ///< Register/algorithm configuration.
    Graph<int> graph;         ///< The interference graph (vertex info = web ID).
};

#endif // REGISTER_ALLOCATOR_H
