#include <iostream>
#include "Map.h"

//builds a 2x3 map, checks its size and tiles, and prints it
//returns 0 if the checks pass, 1 otherwise
int main() {
    Map m(2, 3);
    m.setTile(0, 0, Terrain::HIGH_MOUNTAIN);
    m.setTile(1, 2, Terrain::OCEAN);

    bool sizeOk = m.getRows() == 2 && m.getCols() == 3;
    bool tilesOk = m.getTile(0, 0) == Terrain::HIGH_MOUNTAIN
                && m.getTile(1, 2) == Terrain::OCEAN
                && m.getTile(0, 1) == Terrain::PLAIN;

    std::cout << (sizeOk ? "PASS size\n" : "FAIL size\n");
    std::cout << (tilesOk ? "PASS tiles\n" : "FAIL tiles\n");
    std::cout << "display (expect '^  ' then '  ~'):\n";
    m.display();
    return (sizeOk && tilesOk) ? 0 : 1;
}
