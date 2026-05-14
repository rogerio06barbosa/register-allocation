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
				if (!v->isRemoved()) {
					v->setRemoved(true);

					for (auto& edge : v->getAdj()) {
						auto neighbor = edge.getDest();
						neighbor->setIndegree(neighbor->getIndegree() - 1);
					}

					nodes_remaining--;
					break;
				}
			}
		}
	}

	while (!s.empty()) {
		Vertex<T> *v = s.top();
		s.pop();
		int curr_color = 0;
		bool color_found = false;

		while (!color_found && curr_color < n) {
			for (auto e : v->getAdj()) {
				Vertex<T> *w = e->getDest();

				if (curr_color == w->getColor()) {
					curr_color++;
					continue;
				}

				v->setColor(curr_color);
			}
		}
	}
}