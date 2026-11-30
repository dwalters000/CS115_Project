#ifndef TERRAIN_H
#define TERRAIN_H

//five terrain types on the map
enum class Terrain { HIGH_MOUNTAIN, PLAIN, FOREST, DESERT, OCEAN };

//returns the console symbol for a terrain: ^ . " (space) ~
char terrainSymbol(Terrain t);

#endif
