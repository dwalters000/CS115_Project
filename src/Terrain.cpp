#include "Terrain.h"

//returns the symbol for the given terrain
char terrainSymbol(Terrain t) {
    switch (t) {
        case Terrain::HIGH_MOUNTAIN: return '^';
        case Terrain::PLAIN:         return ' ';
        case Terrain::FOREST:        return '"';
        case Terrain::DESERT:        return '.';
        case Terrain::OCEAN:         return '~';
    }
    return ' ';
}
