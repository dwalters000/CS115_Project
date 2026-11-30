#ifndef MAP_H
#define MAP_H
#include <vector>
#include "Terrain.h"
#include "Graph.h"

//a rectangular grid of terrain tiles
class Map {
private:
    int rows;
    int cols;
    std::vector<std::vector<Terrain>> tiles;
public:
    //creates a map with the given size, with every tile set to PLAIN
    Map(int rows, int cols);
    //returns the number of rows
    int getRows() const;
    //returns the number of columns
    int getCols() const;
    //returns the terrain at the given row and column; the caller must pass valid indices
    Terrain getTile(int row, int col) const;
    //sets the terrain at the given row and column; the caller must pass valid indices
    void setTile(int row, int col, Terrain t);
    //prints the grid to the console using the terrain symbols, one row per line
    void display() const;
    //loads the map from a text file, one row per line; returns false if the file is missing or malformed
    bool loadFromFile(const std::string& filename);
    //fills graph (which must have rows * cols vertices and no edges) with the moves allowed for the character
    //vertex = row * cols + col; blocked terrain gets no edges
    void buildGraph(char character, Graph& graph) const;
};

#endif
