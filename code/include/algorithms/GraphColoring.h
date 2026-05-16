//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_GRAPHCOLORING_H
#define DA2026_PRJ2_T07_G01_GRAPHCOLORING_H

#include "../data_structures/Graph.h"

template <class T>
int getActualActiveDegree(Vertex<T>* v);

template <class T>
int greedyGraphColoringAlgorithm(Graph<T> *G, int N);

template <class T>
int spillingGraphColoringAlgorithm(Graph<T> *g, int n, int k);

#endif //DA2026_PRJ2_T07_G01_GRAPHCOLORING_H