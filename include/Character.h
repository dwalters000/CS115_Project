#ifndef CHARACTER_H
#define CHARACTER_H

#include "Terrain.h"

//base class for the four characters on the map
class Character {
protected:
    char symbol;
    int row;
    int col;

public:
    //creates a character with its console symbol at the given cell
    Character(char symbol, int row, int col);
    //destructor, virtual so derived characters are cleaned up correctly
    virtual ~Character();
    //returns true if this character may stand on the given terrain
    virtual bool canEnter(Terrain t) const = 0;
    //returns the cost to move from one terrain to a neighboring one
    int moveCost(Terrain from, Terrain to) const;
    //returns the console symbol (M, B, F, or G)
    char getSymbol() const;
    //returns the row of the character's cell
    int getRow() const;
    //returns the column of the character's cell
    int getCol() const;
    //moves the character to a new cell
    void setPosition(int newRow, int newCol);
};

//monkey: walks on land, but not in ocean or high mountains
class Monkey : public Character {
public:
    //creates a monkey at the given cell
    Monkey(int row, int col);
    //returns true if the monkey may enter the terrain
    bool canEnter(Terrain t) const override;
};

//bird: flies over mountains, but not over desert
class Bird : public Character {
public:
    //creates a bird at the given cell
    Bird(int row, int col);
    //returns true if the bird may enter the terrain
    bool canEnter(Terrain t) const override;
};

//fish: stays in the ocean
class Fish : public Character {
public:
    //creates a fish at the given cell
    Fish(int row, int col);
    //returns true if the fish may enter the terrain
    bool canEnter(Terrain t) const override;
};

//frog: goes everywhere except high mountains and desert
class Frog : public Character {
public:
    //creates a frog at the given cell
    Frog(int row, int col);
    //returns true if the frog may enter the terrain
    bool canEnter(Terrain t) const override;
};

#endif