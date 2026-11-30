#include <iostream>
#include "Dijkstra.h"

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const char* label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//adds an edge in both directions with the same weight, matching the lab's addEdge
void addUndirected(Graph& g, int a, int b, int w) {
    g.addDirectedEdge(a, b, w);
    g.addDirectedEdge(b, a, w);
}

//runs Dijkstra on the lab 11 five-node example and checks the known distances and paths
//returns 0 if all checks pass, 1 otherwise
int main() {
    //vertices 1..5 are used; vertex 0 is unused, so the graph has 6 vertices
    Graph g(6);
    addUndirected(g, 1, 2, 2);
    addUndirected(g, 1, 4, 5);
    addUndirected(g, 2, 3, 14);
    addUndirected(g, 2, 4, 5);
    addUndirected(g, 2, 5, 4);
    addUndirected(g, 3, 5, 34);
    addUndirected(g, 4, 5, 58);

    int distance[6];
    int predecessor[6];
    int path[maxVertices];
    int failures = 0;

    dijkstra(g, 1, nullptr, 0, distance, predecessor);
    failures += report("all: distance 1 -> 2 is 2", distance[2] == 2);
    failures += report("all: distance 1 -> 3 is 16", distance[3] == 16);
    failures += report("all: distance 1 -> 4 is 5", distance[4] == 5);
    failures += report("all: distance 1 -> 5 is 6", distance[5] == 6);
    int length = buildPath(predecessor, 1, 5, path);
    failures += report("all: path 1 -> 2 -> 5",
        length == 3 && path[0] == 1 && path[1] == 2 && path[2] == 5);

    shortestPathOne(g, 1, 3, distance, predecessor);
    length = buildPath(predecessor, 1, 3, path);
    failures += report("one: 1 -> 3 costs 16", distance[3] == 16);
    failures += report("one: path 1 -> 2 -> 3",
        length == 3 && path[0] == 1 && path[1] == 2 && path[2] == 3);

    int destinations[2] = {4, 5};
    dijkstra(g, 1, destinations, 2, distance, predecessor);
    failures += report("several: 4 costs 5 and 5 costs 6", distance[4] == 5 && distance[5] == 6);

    return failures == 0 ? 0 : 1;
}