#include <iostream>
#include "Terrain.h"

//checks one terrain against its expected symbol and prints PASS or FAIL and returns 0 on pass, 1 on fail.
int check(Terrain t, char expected, const char* name) {
    char actual = terrainSymbol(t);
    if (actual == expected) {
        std::cout << "PASS " << name << "\n";
        return 0;
    }
    std::cout << "FAIL " << name << ": got '" << actual
              << "', expected '" << expected << "'\n";
    return 1;
}

//runs the symbol check for all five terrains
//returns 0 if every check passes, otherwise a 1
int main() {
    int failures = 0;
    failures += check(Terrain::HIGH_MOUNTAIN, '^', "HIGH_MOUNTAIN");
    failures += check(Terrain::PLAIN, ' ', "PLAIN");
    failures += check(Terrain::FOREST, '"', "FOREST");
    failures += check(Terrain::DESERT, '.', "DESERT");
    failures += check(Terrain::OCEAN, '~', "OCEAN");
    if (failures == 0) {
        std::cout << "All terrain symbol checks passed\n";
        return 0;
    }
    std::cout << failures << " check(s) failed\n";
    return 1;
}