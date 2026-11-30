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
//checks that a symbol maps to the expected terrain and is marked valid
//returns 0 on pass, 1 on failure
int checkFromSymbol(char symbol, Terrain expected, const char* name) {
    bool valid = false;
    Terrain actual = terrainFromSymbol(symbol, valid);
    if (valid && actual == expected) {
        std::cout << "PASS symbol '" << symbol << "' -> " << name << "\n";
        return 0;
    }
    std::cout << "FAIL symbol '" << symbol << "' -> " << name << "\n";
    return 1;
}

//checks that an unknown symbol is marked invalid
//returns 0 on pass, 1 on failure
int checkInvalid(char symbol) {
    bool valid = true;
    terrainFromSymbol(symbol, valid);
    if (!valid) {
        std::cout << "PASS symbol '" << symbol << "' rejected\n";
        return 0;
    }
    std::cout << "FAIL symbol '" << symbol << "' was accepted\n";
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
    failures += checkFromSymbol('^', Terrain::HIGH_MOUNTAIN, "HIGH_MOUNTAIN");
    failures += checkFromSymbol(' ', Terrain::PLAIN, "PLAIN");
    failures += checkFromSymbol('"', Terrain::FOREST, "FOREST");
    failures += checkFromSymbol('.', Terrain::DESERT, "DESERT");
    failures += checkFromSymbol('~', Terrain::OCEAN, "OCEAN");
    failures += checkInvalid('x');
    if (failures == 0) {
        std::cout << "All terrain symbol checks passed\n";
        return 0;
    }
    std::cout << failures << " check(s) failed\n";
    return 1;
}
