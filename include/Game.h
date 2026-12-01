#ifndef GAME_H
#define GAME_H

#include <string>
#include "Character.h"
#include "Map.h"

//owns the four characters on a map and handles placement and selection
class Game {
private:
    Map& map;
    Character* characters[4]; //monkey, bird, fish, frog
    int selected;             //index of the selected character, -1 = none

public:
    //creates the four characters, each at cell (0, 0) until placeCharacters is called
    Game(Map& m);
    //frees the four characters
    ~Game();
    //no copying: the game owns its characters
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    //places the four characters at the given cells; returns false and changes nothing if a cell is
    //off the map, a character cannot enter its cell's terrain, or two characters share a cell
    bool placeCharacters(const int startRows[4], const int startCols[4]);
    //selects a character by name (monkey, bird, fish, frog); returns false if the name is unknown
    bool selectCharacterByName(const std::string& name);
    //selects the character standing at the given cell; returns false if no character is there
    bool selectCharacterAt(int row, int col);
    //returns the selected index (0 monkey, 1 bird, 2 fish, 3 frog), or -1 if none is selected
    int getSelected() const;
};

#endif