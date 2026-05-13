//
// Created by roger on 13/05/2026.
//

#include "../../include/algorithms/GraphColoring.h"

template <class T>
int greedyGraphColoringAlgorithm(Graph<T> *g, int n) {
	std::stack<Vertex<T> *> s;
	int nodes_remaining = g->getVertexSet().size();

	for (auto v : g->getVertexSet()) {
		v->setColor(-1);
		v->setRemoved(false);
		v->setIndegree(v->getAdj().size());
	}

	while (nodes_remaining != 0) {
		bool spill = false;

		for (auto v: g->getVertexSet()) {
			if (!v->isRemoved() && v->getIndegree() < n) {
				v->setRemoved(true);
				s.push(v);

				for (auto e : v->getAdj()) {
					auto w = e->getDest();
					w->setIndegree(w->getIndegree() - 1);
				}

				spill = true;
				nodes_remaining--;
				break;
			}
		}

		if (!spill) {
			for (auto v : g->getVertexSet()) {
				

			}
		}
	}

	while (!s.empty()) {
		Vertex<T> *v = s.top();
		s.pop();
		int v_color = 0;

		while (v->getColor() != -1) {
			for (auto e : v->getAdj()) {
				Vertex<T> *w = e->getDest();

				if (v_color == w->getColor()) {
					v_color++;
					continue;
				}

				v->setColor(v_color);
			}
		}
	}
}