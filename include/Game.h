#ifndef GAME_H
#define GAME_H
#include <string>
#include <vector>
#include "Character.h"
#include "Map.h"

//owns the four characters on a map and handles placement, selection, target choice, and movement
class Game {
private:
    Map& map;
    Character* characters[4]; //monkey, bird, fish, frog
    int selected;             //index of the selected character, -1 = none
    bool hasTarget;
    int targetRow;
    int targetCol;
    std::vector<int> path;    //planned path as vertices (row * cols + col), starting at the character's cell
    int pathPos;              //index in path of the character's current cell
    int pathCost;             //total cost of the planned path

    //forgets the target and the planned path
    void clearPlan();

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
    //selects the target cell; returns false if no character is selected, the cell is off the map,
    //or the selected character cannot enter it
    bool selectTarget(int row, int col);
    //plans the shortest path from the selected character to the target; returns false if there is
    //no selection, no target, or no path
    bool planPath();
    //moves the selected character one cell along the planned path; returns false if the path is
    //finished or the next cell holds another character
    bool moveStep();
    //returns the number of cells in the planned path (0 if none)
    int getPathLength() const;
    //returns the vertex (row * cols + col) at index of the planned path
    int getPathVertex(int index) const;
    //returns the total cost of the planned path
    int getPathCost() const;

    //returns the map this game is played on
    const Map& getMap() const;
    //returns the symbol of the character standing at the cell, or 0 if no character is there
    char symbolAt(int row, int col) const;

    //returns true if the cell is still ahead on the planned path (not yet visited)
    bool isOnRemainingPath(int row, int col) const;
};

#endif