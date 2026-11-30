#ifndef TERRAIN_H
#define TERRAIN_H

//five terrain types on the map
enum class Terrain { HIGH_MOUNTAIN, PLAIN, FOREST, DESERT, OCEAN };

//returns the symbol for a terrain: ^ . " (space) ~
char terrainSymbol(Terrain t);

//returns the terrain for a console symbol; valid is set to false if the symbol is unknown
Terrain terrainFromSymbol(char c, bool& valid);

//returns the cost to move from one terrain to a neighboring one, from the course cost table
int terrainCost(Terrain from, Terrain to);

#endif
