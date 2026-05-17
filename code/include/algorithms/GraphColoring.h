//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_GRAPHCOLORING_H
#define DA2026_PRJ2_T07_G01_GRAPHCOLORING_H

#include "../data_structures/Graph.h"

/**
 * @brief Calculates the actual active degree of a vertex in the graph.
 * * An active neighbor is one that is neither removed nor marked for spilling (color -2).
 * * @tparam T Type of the vertex information.
 * @param v Pointer to the vertex whose active degree is to be calculated.
 * @return The number of active neighbors.
 */
template <class T>
int getActualActiveDegree(Vertex<T>* v);

/**
 * @brief Finds the lowest available color for a vertex that does not conflict with its neighbors.
 * @tparam T Type of the vertex information.
 * @param node Pointer to the vertex to assign a color to.
 * @param maxRegisters The maximum number of available colors (registers).
 * @return The lowest available color index, or -1 if none is available.
 */
template <class T>
int findAvailableColor(Vertex<T>* node, int maxRegisters);

/**
 * @brief Executes the greedy graph coloring algorithm (Chaitin's algorithm approach).
 * * Iteratively removes vertices with degree < N, pushing them to a stack. If no such
 * vertex exists, spills the node with the highest degree. Then, pops vertices from
 * the stack and assigns the lowest available color.
 * * @tparam T Type of the vertex information.
 * @param g Pointer to the graph to be colored.
 * @param n The maximum number of available colors (registers).
 * @return The number of colors used, or -1 if the graph cannot be colored with N colors.
 */
template <class T>
int greedyGraphColoringAlgorithm(Graph<T> *g, int n);

/**
 * @brief Executes the graph coloring algorithm with a spilling strategy.
 * * If the basic algorithm fails, it selectively removes up to K vertices (webs)
 * with the highest active degree, marking them as spilled, and retries the coloring.
 * * @tparam T Type of the vertex information.
 * @param g Pointer to the graph to be colored.
 * @param n The maximum number of available colors (registers).
 * @param k The maximum number of nodes allowed to be spilled.
 * @return The number of colors used, or -1 if allocation still fails after spilling K nodes.
 */
template <class T>
int spillingGraphColoringAlgorithm(Graph<T> *g, int n, int k);

#endif //DA2026_PRJ2_T07_G01_GRAPHCOLORING_H