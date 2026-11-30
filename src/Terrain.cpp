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
