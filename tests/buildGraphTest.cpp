#include <iostream>
#include "Map.h"

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const char* label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//counts the nonzero cells of an n x n graph (each directed edge counts once)
int countEdges(Graph& g, int n) {
    int count = 0;
    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            if (g.getEdge(u, v) != 0) {
                count++;
            }
        }
    }
    return count;
}

//builds graphs for the monkey, bird, and fish on a hand-checked 2x2 map
//returns 0 if all checks pass, 1 otherwise
int main() {
    Map m(2, 2);
    m.setTile(0, 0, Terrain::PLAIN);
    m.setTile(0, 1, Terrain::HIGH_MOUNTAIN);
    m.setTile(1, 0, Terrain::FOREST);
    m.setTile(1, 1, Terrain::OCEAN);
    int failures = 0;

    Graph monkey(4);
    m.buildGraph('M', monkey);
    failures += report("monkey: plain -> forest costs 3", monkey.getEdge(0, 2) == 3);
    failures += report("monkey: forest -> plain costs 2", monkey.getEdge(2, 0) == 2);
    failures += report("monkey: 2 edges total", countEdges(monkey, 4) == 2);

    Graph bird(4);
    m.buildGraph('B', bird);
    failures += report("bird: plain -> mountain costs 5", bird.getEdge(0, 1) == 5);
    failures += report("bird: mountain -> plain costs 1", bird.getEdge(1, 0) == 1);
    failures += report("bird: 8 edges total", countEdges(bird, 4) == 8);

    Graph fish(4);
    m.buildGraph('F', fish);
    failures += report("fish: no edges (one ocean cell)", countEdges(fish, 4) == 0);

    return failures == 0 ? 0 : 1;
}