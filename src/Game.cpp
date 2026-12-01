#include "Game.h"

//names of the four characters, in index order
static const char* names[4] = {"monkey", "bird", "fish", "frog"};

//creates the four characters, each at cell (0, 0) until placeCharacters is called
Game::Game(Map& m) : map(m), selected(-1) {
    characters[0] = new Monkey(0, 0);
    characters[1] = new Bird(0, 0);
    characters[2] = new Fish(0, 0);
    characters[3] = new Frog(0, 0);
}

//frees the four characters
Game::~Game() {
    for (int i = 0; i < 4; i++) {
        delete characters[i];
    }
}

//places the four characters at the given cells; returns false and changes nothing if a cell is
//off the map, a character cannot enter its cell's terrain, or two characters share a cell
bool Game::placeCharacters(const int startRows[4], const int startCols[4]) {
    bool ok = true;
    for (int i = 0; i < 4; i++) {
        bool onMap = startRows[i] >= 0 && startRows[i] < map.getRows()
                  && startCols[i] >= 0 && startCols[i] < map.getCols();
        if (!onMap) {
            ok = false;
        } else if (!characters[i]->canEnter(map.getTile(startRows[i], startCols[i]))) {
            ok = false;
        }
        for (int j = 0; j < i; j++) {
            if (startRows[i] == startRows[j] && startCols[i] == startCols[j]) {
                ok = false;
            }
        }
    }

    if (ok) {
        for (int i = 0; i < 4; i++) {
            characters[i]->setPosition(startRows[i], startCols[i]);
        }
    }
    return ok;
}

//selects a character by name (monkey, bird, fish, frog); returns false if the name is unknown
bool Game::selectCharacterByName(const std::string& name) {
    for (int i = 0; i < 4; i++) {
        if (name == names[i]) {
            selected = i;
            return true;
        }
    }
    return false;
}

//selects the character standing at the given cell; returns false if no character is there
bool Game::selectCharacterAt(int row, int col) {
    for (int i = 0; i < 4; i++) {
        if (characters[i]->getRow() == row && characters[i]->getCol() == col) {
            selected = i;
            return true;
        }
    }
    return false;
}

//returns the selected index (0 monkey, 1 bird, 2 fish, 3 frog), or -1 if none is selected
int Game::getSelected() const {
    return selected;
}