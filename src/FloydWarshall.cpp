#include "FloydWarshall.h"

//all-pairs shortest paths by dynamic programming (Floyd-Warshall); runs in O(n^3)
void floydWarshall(Graph& graph, std::vector<std::vector<int>>& distance,
                   std::vector<std::vector<int>>& predecessor) {
    int n = graph.getNumVertices();

    //start: direct edges only
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int w = graph.getEdge(i, j);
            if (i == j) {
                distance[i][j] = 0;
                predecessor[i][j] = -1;
            } else if (w != 0) {
                distance[i][j] = w;
                predecessor[i][j] = i;
            } else {
                distance[i][j] = INF;
                predecessor[i][j] = -1;
            }
        }
    }

    //step k: vertex k may now be used as a stop
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (distance[i][k] != INF) {
                for (int j = 0; j < n; j++) {
                    if (distance[k][j] != INF
                        && distance[i][k] + distance[k][j] < distance[i][j]) {
                        distance[i][j] = distance[i][k] + distance[k][j];
                        predecessor[i][j] = predecessor[k][j];
                    }
                }
            }
        }
    }
}