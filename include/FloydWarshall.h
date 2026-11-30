#ifndef FLOYD_WARSHALL_H
#define FLOYD_WARSHALL_H

#include <vector>
#include "Dijkstra.h"

//all-pairs shortest paths by dynamic programming; distance and predecessor must be n x n,
//where n is the vertex count. predecessor -1 = none.
void floydWarshall(Graph& graph, std::vector<std::vector<int>>& distance,
                   std::vector<std::vector<int>>& predecessor);

#endif