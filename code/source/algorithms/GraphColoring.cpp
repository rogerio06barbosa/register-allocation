//
// Created by roger on 13/05/2026.
//

#include "../../include/algorithms/GraphColoring.h"
#include "../../include/RegisterAllocator.h"

#include <stack>

template <class T>
int greedyGraphColoringAlgorithm(Graph<T> *g, int n) {
	std::stack<Vertex<T> *> s;
	int nodes_remaining = g->getVertexSet().size();
	int max_color_used = -1;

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
						auto neighbor = edge->getDest();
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

		v->setRemoved(false);
		int curr_color = 0;
		bool color_assigned = false;

		while (!color_assigned && curr_color < n) {
			bool conflict = false;

			for (auto e : v->getAdj()) {
				if (e == nullptr) continue;
				Vertex<T> *w = e->getDest();
				if (w == nullptr) continue;

				if (!w->isRemoved() && w->getColor() == curr_color && w->getColor() != -1) {
					conflict = true;
					break;
				}
			}

			if (!conflict) {
				v->setColor(curr_color);
				color_assigned = true;
				if (curr_color > max_color_used) {
					max_color_used = curr_color;
				}
			} else {
				curr_color++;

				if (curr_color > g->getVertexSet().size()) {
					cerr << "  [Algo Error] Graph structure conflict detected. Forcing color assignment to avoid freeze.\n";
					v->setColor(curr_color);
					color_assigned = true;
				}

				if (curr_color >= n) {
					return -1;
				}
			}
		}
	}

	return max_color_used + 1;
}

template int greedyGraphColoringAlgorithm<Web>(Graph<Web>* g, int n);