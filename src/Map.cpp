#include <iostream>
#include "Map.h"
#include <fstream>
#include <string>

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

//loads the map from a text file, one row per line; returns false if the file cannot be opened,
//is empty, has rows of different lengths, or has an unknown symbol
bool Map::loadFromFile(const std::string& filename) {
    std::ifstream in(filename.c_str());
    if (!in) {
        return false;
    }
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        lines.push_back(line);
    }
    if (lines.empty() || lines[0].empty()) {
        return false;
    }
    int newCols = static_cast<int>(lines[0].size());
    std::vector<std::vector<Terrain>> newTiles;
    bool ok = true;
    for (size_t r = 0; r < lines.size() && ok; ++r) {
        if (static_cast<int>(lines[r].size()) != newCols) {
            ok = false;
        }
        std::vector<Terrain> row;
        for (size_t c = 0; c < lines[r].size() && ok; ++c) {
            bool valid = false;
            Terrain t = terrainFromSymbol(lines[r][c], valid);
            if (valid) {
                row.push_back(t);
            } else {
                ok = false;
            }
        }
        if (ok) {
            newTiles.push_back(row);
        }
    }
    if (!ok) {
        return false;
    }
    rows = static_cast<int>(lines.size());
    cols = newCols;
    tiles = newTiles;
    return true;
}
