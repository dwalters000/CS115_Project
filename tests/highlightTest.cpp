#include <iostream>
#include <string>
#include "Console.h"
#include "Game.h"

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const std::string& label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//checks that the planned path is marked on the cells still ahead, and that a visited cell is cleared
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

    game.selectCharacterAt(0, 0);
    failures += report("no highlight before a path is planned",
        renderGame(game) == "M  \nG^ \nFB \n");

    game.selectTarget(2, 2);
    game.planPath();
    failures += report("path cells are marked", renderGame(game) == "M**\nG^*\nFB*\n");

    game.moveStep();
    failures += report("visited cell is no longer marked", renderGame(game) == " M*\nG^*\nFB*\n");

    return failures == 0 ? 0 : 1;
}