#include <iostream>
#include "Map.h"

//creates a map with the given size, with every tile set to PLAIN
Map::Map(int rows, int cols)
    : rows(rows), cols(cols), tiles(rows, std::vector<Terrain>(cols, Terrain::PLAIN)) {
}

//returns the number of rows
int Map::getRows() const {
    return rows;
}

//returns the number of columns
int Map::getCols() const {
    return cols;
}

//returns the terrain at the given row and column; the caller must pass valid indices
Terrain Map::getTile(int row, int col) const {
    return tiles[row][col];
}

//sets the terrain at the given row and column; the caller must pass valid indices
void Map::setTile(int row, int col, Terrain t) {
    tiles[row][col] = t;
}

//prints the grid to the console using the terrain symbols, one row per line
void Map::display() const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            std::cout << terrainSymbol(tiles[r][c]);
        }
        std::cout << "\n";
    }
}
