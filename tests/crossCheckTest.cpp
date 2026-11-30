#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>
#include "Dijkstra.h"
#include "FloydWarshall.h"

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const std::string& label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//fills an empty graph with random directed edges; each ordered pair gets an edge with probability p,
//and weights are random integers in [minW, maxW]. The same seed always gives the same graph.
void randomGraph(Graph& g, double p, int minW, int maxW, unsigned int seed) {
    int n = g.getNumVertices();
    std::mt19937 gen(seed);
    std::uniform_real_distribution<double> coin(0.0, 1.0);
    std::uniform_int_distribution<int> weight(minW, maxW);
    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            if (u != v && coin(gen) < p) {
                g.addDirectedEdge(u, v, weight(gen));
            }
        }
    }
}

//compares Floyd-Warshall with Dijkstra run from every source on seeded random graphs
//returns 0 if every distance matches, 1 otherwise
int main() {
    int sizes[3] = {5, 20, 50};
    double probabilities[3] = {0.1, 0.5, 0.9};
    int failures = 0;

    for (int a = 0; a < 3; a++) {
        for (int b = 0; b < 3; b++) {
            int n = sizes[a];
            Graph g(n);
            randomGraph(g, probabilities[b], 1, 20, 100 + 3 * a + b);

            std::vector<std::vector<int>> fwDistance(n, std::vector<int>(n, 0));
            std::vector<std::vector<int>> fwPredecessor(n, std::vector<int>(n, -1));
            floydWarshall(g, fwDistance, fwPredecessor);

            bool same = true;
            std::vector<int> dDistance(n, 0);
            std::vector<int> dPredecessor(n, -1);
            for (int s = 0; s < n; s++) {
                dijkstra(g, s, nullptr, 0, dDistance.data(), dPredecessor.data());
                for (int v = 0; v < n; v++) {
                    if (dDistance[v] != fwDistance[s][v]) {
                        same = false;
                    }
                }
            }

            std::ostringstream label;
            label << "n=" << n << " p=" << probabilities[b];
            failures += report(label.str(), same);
        }
    }

    return failures == 0 ? 0 : 1;
}