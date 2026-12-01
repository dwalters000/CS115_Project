#ifndef LEVEL_H
#define LEVEL_H

#include <string>

//loads a level file: one "map <path>" line, then one "<name> <row> <col>" line for each of
//monkey, bird, fish, and frog. Returns false and sets error if the file is missing or malformed.
bool loadLevel(const std::string& filename, std::string& mapPath,
               int startRows[4], int startCols[4], std::string& error);

#endif