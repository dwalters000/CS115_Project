#include <iostream>
#include <string>
#include "Character.h"

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const std::string& label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//checks each character's symbol and its entry rules on all five terrains, plus two move costs
//returns 0 if all checks pass, 1 otherwise
int main() {
    Monkey monkey(0, 0);
    Bird bird(0, 1);
    Fish fish(1, 0);
    Frog frog(1, 1);
    Character* all[4] = {&monkey, &bird, &fish, &frog};
    char symbols[4] = {'M', 'B', 'F', 'G'};
    Terrain terrains[5] = {Terrain::HIGH_MOUNTAIN, Terrain::PLAIN, Terrain::FOREST,
                           Terrain::DESERT, Terrain::OCEAN};
    //expected[c][t] is true if character c may enter terrain t
    bool expected[4][5] = {
        {false, true, true, true, false},   //monkey
        {true, true, true, false, true},    //bird
        {false, false, false, false, true}, //fish
        {false, true, true, false, true}    //frog
    };
    int failures = 0;

    for (int c = 0; c < 4; c++) {
        std::string name(1, symbols[c]);
        failures += report("symbol " + name + " is correct", all[c]->getSymbol() == symbols[c]);

        bool rulesOk = true;
        for (int t = 0; t < 5; t++) {
            if (all[c]->canEnter(terrains[t]) != expected[c][t]) {
                rulesOk = false;
            }
        }
        failures += report("entry rules for " + name + " match on all five terrains", rulesOk);
    }

    failures += report("plain -> mountain costs 5", monkey.moveCost(Terrain::PLAIN, Terrain::HIGH_MOUNTAIN) == 5);
    failures += report("mountain -> plain costs 1", monkey.moveCost(Terrain::HIGH_MOUNTAIN, Terrain::PLAIN) == 1);

    return failures == 0 ? 0 : 1;
}