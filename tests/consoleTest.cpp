#include <iostream>
#include <string>
#include "Console.h"

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const std::string& label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//runs a scripted session: select the monkey, target a cell, then press Enter to move
//returns 0 if all checks pass, 1 otherwise
int main() {
    Map m(3, 3);
    m.setTile(1, 1, Terrain::HIGH_MOUNTAIN);
    m.setTile(2, 0, Terrain::OCEAN);
    m.setTile(2, 1, Terrain::FOREST);
    Game game(m);
    int rows[4] = {0, 2, 2, 1};
    int cols[4] = {0, 1, 0, 0};
    game.placeCharacters(rows, cols);
    int failures = 0;

    failures += report("select by name", handleCommand(game, "select monkey") == "selected monkey");
    failures += report("select off-map coordinate gives an error",
        handleCommand(game, "select 9 9").find("error") == 0);
    failures += report("select by coordinate", handleCommand(game, "select 0 0") == "selected");
    failures += report("target (2,2) plans 4 steps",
        handleCommand(game, "target 2 2").find("path planned: 4 steps") == 0);
    failures += report("target on mountain gives an error",
        handleCommand(game, "target 1 1").find("error") == 0);

    bool moves = true;
    for (int i = 0; i < 4; i++) {
        if (handleCommand(game, "") != "moved") {
            moves = false;
        }
    }
    failures += report("four Enter presses move the monkey", moves);
    failures += report("fifth Enter is refused", handleCommand(game, "").find("no move") == 0);
    failures += report("unknown command gives an error", handleCommand(game, "fly").find("error") == 0);

    return failures == 0 ? 0 : 1;
}