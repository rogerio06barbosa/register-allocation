//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H
#define DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H

#include <string>

#include "data_structures/Graph.h"

using namespace std;

struct Web;

/**
 * @brief Models the interference between variable webs as an undirected graph.
 */
class InterferenceGraph {
    Graph<Web> graph;
    vector<Web> webs;

public:
    /**
     * @brief Default constructor for InterferenceGraph.
     */
    InterferenceGraph();

    /**
     * @brief Constructs an InterferenceGraph with a specific set of webs.
     * @param inputWebs A vector of webs to initialize the graph.
     */
    InterferenceGraph(const vector<Web> &inputWebs);

    /**
     * @brief Checks if two distinct webs interfere (i.e., their live ranges overlap).
     * @param a The first Web to compare.
     * @param b The second Web to compare.
     * @return True if the webs overlap and interfere, False otherwise.
     */
    bool checkWebsInterfere(const Web& a, const Web& b);

    /**
     * @brief Builds the interference graph.
     * * Adds all webs as vertices to the graph and creates undirected edges
     * between any pair of webs that interfere.
     */
    void build();

    /**
     * @brief Maps the colors assigned by the graph coloring algorithm back to the webs.
     * * Updates the assignedRegister field of each Web structure based on the color
     * of its corresponding vertex in the graph.
     */
    void updateAssignedRegisters();

    /**
     * @brief Retrieves the underlying graph object.
     * @return A reference to the Graph structure containing the webs.
     */
    Graph<Web>& getGraph();

    /**
     * @brief Retrieves the vector of webs currently tracked by the interference graph.
     * @return A reference to the vector of Web structures.
     */
    vector<Web>& getWebs();
};

#endif //DA2026_PRJ2_T07_G01_INTERFERENCEGRAPH_H