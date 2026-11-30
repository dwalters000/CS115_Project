#include "Character.h"

//creates a character with its console symbol at the given cell
Character::Character(char symbol, int row, int col) : symbol(symbol), row(row), col(col) {
}

//destructor: nothing to free
Character::~Character() {
}

//returns the cost to move from one terrain to a neighboring one
int Character::moveCost(Terrain from, Terrain to) const {
    return terrainCost(from, to);
}

//returns the console symbol (M, B, F, or G)
char Character::getSymbol() const {
    return symbol;
}

//returns the row of the character's cell
int Character::getRow() const {
    return row;
}

//returns the column of the character's cell
int Character::getCol() const {
    return col;
}

//moves the character to a new cell
void Character::setPosition(int newRow, int newCol) {
    row = newRow;
    col = newCol;
}

//creates a monkey at the given cell
Monkey::Monkey(int row, int col) : Character('M', row, col) {
}

//returns true if the monkey may enter the terrain
bool Monkey::canEnter(Terrain t) const {
    return t != Terrain::OCEAN && t != Terrain::HIGH_MOUNTAIN;
}

//creates a bird at the given cell
Bird::Bird(int row, int col) : Character('B', row, col) {
}

//returns true if the bird may enter the terrain
bool Bird::canEnter(Terrain t) const {
    return t != Terrain::DESERT;
}

//creates a fish at the given cell
Fish::Fish(int row, int col) : Character('F', row, col) {
}

//returns true if the fish may enter the terrain
bool Fish::canEnter(Terrain t) const {
    return t == Terrain::OCEAN;
}

//creates a frog at the given cell
Frog::Frog(int row, int col) : Character('G', row, col) {
}

//returns true if the frog may enter the terrain
bool Frog::canEnter(Terrain t) const {
    return t != Terrain::HIGH_MOUNTAIN && t != Terrain::DESERT;
}