#include <iostream>
#include "Graph.h"

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const char* label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//builds a hand-checked 2x2 directed graph and checks its edges and neighbors
//returns 0 if all checks pass, 1 otherwise
int main() {
    Graph g(2);
    g.addDirectedEdge(0, 1, 5);
    g.addDirectedEdge(1, 0, 1);
    int adj[2];
    int failures = 0;
    failures += report("size is 2", g.getNumVertices() == 2);
    failures += report("0 -> 1 costs 5", g.getEdge(0, 1) == 5);
    failures += report("1 -> 0 costs 1", g.getEdge(1, 0) == 1);
    failures += report("no self edge", g.getEdge(0, 0) == 0);
    failures += report("vertex 0 neighbor is 1", g.getAdjacent(0, adj) == 1 && adj[0] == 1);
    failures += report("vertex 1 neighbor is 0", g.getAdjacent(1, adj) == 1 && adj[0] == 0);
    return failures == 0 ? 0 : 1;
}