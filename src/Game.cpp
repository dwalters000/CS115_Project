#include "Game.h"
#include "Dijkstra.h"

//names of the four characters, in index order
static const char* names[4] = {"monkey", "bird", "fish", "frog"};

//creates the four characters, each at cell (0, 0) until placeCharacters is called
Game::Game(Map& m) : map(m), selected(-1), hasTarget(false), targetRow(0), targetCol(0),
                     pathPos(0), pathCost(0) {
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

//forgets the target and the planned path
void Game::clearPlan() {
    hasTarget = false;
    targetRow = 0;
    targetCol = 0;
    path.clear();
    pathPos = 0;
    pathCost = 0;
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
            clearPlan();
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
            clearPlan();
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

//selects the target cell; returns false if no character is selected, the cell is off the map,
//or the selected character cannot enter it
bool Game::selectTarget(int row, int col) {
    if (selected == -1) {
        return false;
    }
    bool onMap = row >= 0 && row < map.getRows() && col >= 0 && col < map.getCols();
    if (!onMap) {
        return false;
    }
    if (!characters[selected]->canEnter(map.getTile(row, col))) {
        return false;
    }
    clearPlan();
    hasTarget = true;
    targetRow = row;
    targetCol = col;
    return true;
}

//plans the shortest path from the selected character to the target; cells held by other characters
//are treated as blocked; returns false if there is no selection, no target, or no path
bool Game::planPath() {
    path.clear();
    pathPos = 0;
    pathCost = 0;
    if (selected == -1 || !hasTarget) {
        return false;
    }

    int cols = map.getCols();
    int n = map.getRows() * cols;
    Graph graph(n);
    map.buildGraph(characters[selected]->getSymbol(), graph);

    //other characters block their cells: remove every edge into or out of those cells
    for (int i = 0; i < 4; i++) {
        if (i != selected) {
            int blocked = characters[i]->getRow() * cols + characters[i]->getCol();
            for (int v = 0; v < n; v++) {
                graph.addDirectedEdge(v, blocked, 0);
                graph.addDirectedEdge(blocked, v, 0);
            }
        }
    }

    int source = characters[selected]->getRow() * cols + characters[selected]->getCol();
    int destination = targetRow * cols + targetCol;
    std::vector<int> distance(n, 0);
    std::vector<int> predecessor(n, -1);
    shortestPathOne(graph, source, destination, distance.data(), predecessor.data());
    if (distance[destination] == INF) {
        return false;
    }

    std::vector<int> cells(n, 0);
    int length = buildPath(predecessor.data(), source, destination, cells.data());
    if (length == 0) {
        return false;
    }
    path.assign(cells.begin(), cells.begin() + length);
    pathCost = distance[destination];
    return true;
}

//moves the selected character one cell along the planned path; returns false if the path is
//finished or the next cell holds another character
bool Game::moveStep() {
    if (selected == -1 || pathPos + 1 >= static_cast<int>(path.size())) {
        return false;
    }
    int cols = map.getCols();
    int next = path[pathPos + 1];
    int nextRow = next / cols;
    int nextCol = next % cols;
    for (int i = 0; i < 4; i++) {
        if (i != selected && characters[i]->getRow() == nextRow && characters[i]->getCol() == nextCol) {
            return false;
        }
    }
    characters[selected]->setPosition(nextRow, nextCol);
    pathPos++;
    return true;
}

//returns the number of cells in the planned path (0 if none)
int Game::getPathLength() const {
    return static_cast<int>(path.size());
}

//returns the vertex (row * cols + col) at index of the planned path
int Game::getPathVertex(int index) const {
    return path[index];
}

//returns the total cost of the planned path
int Game::getPathCost() const {
    return pathCost;
}
//returns the map this game is played on
const Map& Game::getMap() const {
    return map;
}

//returns the symbol of the character standing at the cell, or 0 if no character is there
char Game::symbolAt(int row, int col) const {
    for (int i = 0; i < 4; i++) {
        if (characters[i]->getRow() == row && characters[i]->getCol() == col) {
            return characters[i]->getSymbol();
        }
    }
    return 0;
}
//returns true if the cell is still ahead on the planned path (not yet visited)
bool Game::isOnRemainingPath(int row, int col) const {
    int vertex = row * map.getCols() + col;
    bool found = false;
    for (int i = pathPos + 1; i < static_cast<int>(path.size()); i++) {
        if (path[i] == vertex) {
            found = true;
        }
    }
    return found;
}