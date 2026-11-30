#include "Terrain.h"

//returns the symbol for the given terrain
char terrainSymbol(Terrain t) {
    switch (t) {
        case Terrain::HIGH_MOUNTAIN: return '^';
        case Terrain::PLAIN: return ' ';
        case Terrain::FOREST: return '"';
        case Terrain::DESERT: return '.';
        case Terrain::OCEAN: return '~';
    }
    return ' ';
}
//returns the terrain for a console symbol; valid is set to false if the symbol is unknown
Terrain terrainFromSymbol(char c, bool& valid) {
    valid = true;
    if (c == '^') return Terrain::HIGH_MOUNTAIN;
    if (c == ' ') return Terrain::PLAIN;
    if (c == '"') return Terrain::FOREST;
    if (c == '.') return Terrain::DESERT;
    if (c == '~') return Terrain::OCEAN;
    valid = false;
    return Terrain::PLAIN;
}
//returns the cost to move from one terrain to a neighboring one, from the course cost table
int terrainCost(Terrain from, Terrain to) {
    static const int costs[5][5] = {
        {2, 1, 1, 1, 10}, //from HIGH_MOUNTAIN
        {5, 1, 3, 2, 2},  //from PLAIN
        {6, 2, 3, 2, 5},  //from FOREST
        {10, 2, 3, 2, 3}, //from DESERT
        {10, 3, 3, 3, 1}  //from OCEAN
    };
    return costs[static_cast<int>(from)][static_cast<int>(to)];
}