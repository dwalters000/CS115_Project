#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <climits>
#include "Graph.h"
#include "PriorityQueue.h"

//"infinity" for distances that have not been reached
const int INF = INT_MAX;

//runs Dijkstra from source; numTargets 0 means finish every vertex, otherwise stop once all targets are done
//distance[v] and predecessor[v] hold the results (predecessor -1 = none)
void dijkstra(Graph& graph, int source, int targets[], int numTargets, int distance[], int predecessor[]);

//shortest path from source to one destination
void shortestPathOne(Graph& graph, int source, int destination, int distance[], int predecessor[]);

//writes the path from source to destination into path[] in forward order and returns its length;
//returns 0 if the destination is unreachable. path[] must hold maxVertices entries.
int buildPath(const int predecessor[], int source, int destination, int path[]);

#endif