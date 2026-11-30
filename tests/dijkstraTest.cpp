#include <iostream>
#include "Dijkstra.h"

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const char* label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//runs Dijkstra on a hand-checked graph and checks distances, unreachable vertices, and paths
//returns 0 if all checks pass, 1 otherwise
int main() {
    Graph g(5);
    g.addDirectedEdge(0, 1, 4);
    g.addDirectedEdge(0, 2, 1);
    g.addDirectedEdge(2, 1, 2);
    g.addDirectedEdge(1, 3, 5);
    g.addDirectedEdge(2, 3, 8);

    int distance[5];
    int predecessor[5];
    int path[maxVertices];
    int failures = 0;

    shortestPathOne(g, 0, 0, distance, predecessor);
    failures += report("source to itself is 0", distance[0] == 0);
    failures += report("path to itself has length 1", buildPath(predecessor, 0, 0, path) == 1);

    shortestPathOne(g, 0, 3, distance, predecessor);
    failures += report("distance 0 -> 1 is 3", distance[1] == 3);
    failures += report("distance 0 -> 3 is 8", distance[3] == 8);
    int length = buildPath(predecessor, 0, 3, path);
    bool pathOk = length == 4 && path[0] == 0 && path[1] == 2 && path[2] == 1 && path[3] == 3;
    failures += report("path is 0 -> 2 -> 1 -> 3", pathOk);

    shortestPathOne(g, 0, 4, distance, predecessor);
    failures += report("unreachable vertex 4 is INF", distance[4] == INF);
    failures += report("buildPath returns 0 for unreachable target", buildPath(predecessor, 0, 4, path) == 0);

    return failures == 0 ? 0 : 1;
}