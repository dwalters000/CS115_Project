#include <iostream>
#include <string>
#include "Game.h"

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const std::string& label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//checks target rules, path planning, path cost, movement, and routing around other characters
//returns 0 if all checks pass, 1 otherwise
int main() {
    Map m(3, 3);
    m.setTile(1, 1, Terrain::HIGH_MOUNTAIN);
    m.setTile(2, 0, Terrain::OCEAN);
    m.setTile(2, 1, Terrain::FOREST);
    int failures = 0;

    //game A: monkey (0,0), bird (2,1), fish (2,0), frog (1,0)
    Game a(m);
    int rowsA[4] = {0, 2, 2, 1};
    int colsA[4] = {0, 1, 0, 0};
    failures += report("placement accepted", a.placeCharacters(rowsA, colsA));
    a.selectCharacterAt(0, 0);
    failures += report("target on mountain rejected for monkey", !a.selectTarget(1, 1));
    failures += report("target on ocean rejected for monkey", !a.selectTarget(2, 0));
    failures += report("off-map target rejected", !a.selectTarget(5, 5));

    failures += report("path to (2,2) planned", a.selectTarget(2, 2) && a.planPath());
    failures += report("path has 5 cells", a.getPathLength() == 5);
    failures += report("path cost is 4", a.getPathCost() == 4);

    Monkey mk(0, 0);
    bool enterable = true;
    for (int i = 0; i < a.getPathLength(); i++) {
        int v = a.getPathVertex(i);
        if (!mk.canEnter(m.getTile(v / 3, v % 3))) {
            enterable = false;
        }
    }
    failures += report("every path cell is enterable by the monkey", enterable);

    bool stepsOk = a.moveStep() && a.moveStep() && a.moveStep() && a.moveStep() && !a.moveStep();
    failures += report("four steps succeed, then the path is finished", stepsOk);

    //game B: monkey (0,0), bird (1,2), fish (2,0), frog (1,0): the bird sits on the only route
    Game b(m);
    int rowsB[4] = {0, 1, 2, 1};
    int colsB[4] = {0, 2, 0, 0};
    b.placeCharacters(rowsB, colsB);
    b.selectCharacterAt(0, 0);
    b.selectTarget(2, 2);
    failures += report("bird on the only route: no path planned", !b.planPath());

    //game C: monkey (0,0), bird (0,1), fish (2,0), frog (1,0): bird and frog block both exits
    Game c(m);
    int rowsC[4] = {0, 0, 2, 1};
    int colsC[4] = {0, 1, 0, 0};
    c.placeCharacters(rowsC, colsC);
    c.selectCharacterAt(0, 0);
    failures += report("monkey boxed in: no path planned", c.selectTarget(2, 2) && !c.planPath());

    return failures == 0 ? 0 : 1;
}