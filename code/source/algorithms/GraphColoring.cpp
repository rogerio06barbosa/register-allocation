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
int greedyGraphColoringAlgorithm(Graph<T> *g, int n) {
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

	while (!s.empty()) {
		Vertex<T> *v = s.top();
		s.pop();

		if (v->getColor() == -2) {
			continue;
		}

		v->setRemoved(false);
		int curr_color = 0;
		bool color_assigned = false;

		while (!color_assigned) {
			bool conflict = false;

			for (auto e : v->getAdj()) {
				if (e == nullptr) continue;
				Vertex<T> *w = e->getDest();
				if (w == nullptr || w->isRemoved()) continue;

				if (w->getColor() == -1 || w->getColor() == -2) continue;

				if (w->getColor() == curr_color && w->getColor() != -1) {
					conflict = true;
					break;
				}
			}

			if (!conflict) {
				v->setColor(curr_color);
				color_assigned = true;
				if (curr_color > minColorsUsed) {
					minColorsUsed = curr_color;
				}
			} else {
				curr_color++;

				if (curr_color >= n) {
					return -1;
				}
			}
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