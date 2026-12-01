#include <iostream>
#include <string>
#include "Game.h"

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const std::string& label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//checks placement rules and selection by name and by coordinate on a 2x2 map
//returns 0 if all checks pass, 1 otherwise
int main() {
    Map m(2, 2);
    m.setTile(0, 0, Terrain::PLAIN);
    m.setTile(0, 1, Terrain::HIGH_MOUNTAIN);
    m.setTile(1, 0, Terrain::FOREST);
    m.setTile(1, 1, Terrain::OCEAN);
    int failures = 0;

    //start cells in index order: monkey, bird, fish, frog
    Game game(m);
    int goodRows[4] = {0, 0, 1, 1};
    int goodCols[4] = {0, 1, 1, 0};
    failures += report("valid start cells accepted", game.placeCharacters(goodRows, goodCols));
    failures += report("select bird by name", game.selectCharacterByName("bird") && game.getSelected() == 1);
    failures += report("unknown name rejected", !game.selectCharacterByName("dragon"));
    failures += report("selection unchanged after rejected name", game.getSelected() == 1);
    failures += report("select fish by coordinate (1,1)", game.selectCharacterAt(1, 1) && game.getSelected() == 2);
    failures += report("off-map coordinate rejected", !game.selectCharacterAt(5, 5));

    Game shared(m);
    int sharedRows[4] = {0, 0, 1, 0};
    int sharedCols[4] = {0, 1, 1, 0};
    failures += report("two characters on one cell rejected", !shared.placeCharacters(sharedRows, sharedCols));

    Game blocked(m);
    int blockedRows[4] = {1, 0, 0, 1};
    int blockedCols[4] = {0, 1, 0, 1};
    failures += report("fish on plain rejected", !blocked.placeCharacters(blockedRows, blockedCols));

    Game offMap(m);
    int offRows[4] = {5, 0, 1, 1};
    int offCols[4] = {5, 1, 1, 0};
    failures += report("off-map start rejected", !offMap.placeCharacters(offRows, offCols));

    return failures == 0 ? 0 : 1;
}