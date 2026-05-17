//
// Created by roger on 13/05/2026.
//

#include "../../include/algorithms/GraphColoring.h"
#include "../../include/RegisterAllocator.h"

#include <stack>

template <class T>
int getActualActiveDegree(Vertex<T>* v) {
	int degree = 0;
	for (auto e : v->getAdj()) {
		auto dest = e->getDest();
		if (dest != nullptr && !dest->isRemoved() && dest->getColor() != -2) {
			degree++;
		}
	}
	return degree;
}

template <class T>
int findAvailableColor(Vertex<T>* node, int maxRegisters) {
	std::set<int> usedColors;

	for (auto e : node->getAdj()) {
		if (e == nullptr) continue;
		auto w = e->getDest();

		if (w != nullptr && !w->isRemoved() && w->getColor() >= 0) {
			usedColors.insert(w->getColor());
		}
	}

	for (int r = 0; r < maxRegisters; ++r) {
		if (usedColors.find(r) == usedColors.end()) {
			return r;
		}
	}

	return -1;
}

template <class T>
int greedyGraphColoringAlgorithm(Graph<T> *g, int n) {
	// 1. Clearing cliques
	stack<Vertex<T> *> s;
	int nodes_remaining = 0;
	int minColorsUsed = -1;

	for (auto v : g->getVertexSet()) {
		if (v->getColor() == -2) {
			v->setRemoved(true);
			continue;
		}

		v->setColor(-1);
		v->setRemoved(false);
		nodes_remaining++;
	}

	while (nodes_remaining != 0) {
		bool toSpill = false;

		for (auto v: g->getVertexSet()) {
			if (!v->isRemoved()) {
				int currentActiveDegree = getActualActiveDegree(v);

				if (currentActiveDegree < n) {
					v->setRemoved(true);
					s.push(v);
					toSpill = true;
					nodes_remaining--;
					break;
				}
			}
		}

		if (!toSpill) {
			for (auto v : g->getVertexSet()) {
				if (!v->isRemoved()) {
					v->setRemoved(true);
					s.push(v);
					nodes_remaining--;
					toSpill = true;
					break;
				}
			}
		}
	}

	// 2. Coloring phase
	while (!s.empty()) {
		Vertex<T> *v = s.top();
		s.pop();

		if (v->getColor() == -2) {
			continue;
		}

		v->setRemoved(false);

		int assignedColor = findAvailableColor(v, n);

		if (assignedColor == -1) {
			return -1;
		}

		v->setColor(assignedColor);
		if (assignedColor > minColorsUsed) {
			minColorsUsed = assignedColor;
		}
	}

	return minColorsUsed + 1;
}

template <class T>
int spillingGraphColoringAlgorithm(Graph<T> *g, int n, int k) {
	int numColorsUsed = greedyGraphColoringAlgorithm(g, n);
	if (numColorsUsed != -1) return numColorsUsed;

	vector<Vertex<T>*> websSpilled;

	for (int i = 0; i < k; i++) {
		for (auto v : g->getVertexSet()) {
			v->setRemoved(false);
		}

		Vertex<T>* candidateToSpill = nullptr;
		int maxDegree = -1;

		for (auto v : g->getVertexSet()) {
			if (v->getColor() == -2) continue;

			int currentDegree = getActualActiveDegree(v);

			if (currentDegree > maxDegree) {
				maxDegree = currentDegree;
				candidateToSpill = v;
			}
		}

		if (candidateToSpill == nullptr) break;

		candidateToSpill->setColor(-2);
		websSpilled.push_back(candidateToSpill);

		numColorsUsed = greedyGraphColoringAlgorithm(g, n);
		if (numColorsUsed != -1) return numColorsUsed;
	}

	for (auto vSpilled : websSpilled) {
		vSpilled->setColor(-1);
	}

	return -1;
}

template int greedyGraphColoringAlgorithm<Web>(Graph<Web>* g, int n);
template int spillingGraphColoringAlgorithm<Web>(Graph<Web>* g, int n, int k);
template int getActualActiveDegree<Web>(Vertex<Web>* v);
template int findAvailableColor<Web>(Vertex<Web>* node, int maxRegisters);
