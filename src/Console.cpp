#include <sstream>
#include <string>
#include "Console.h"

//parses one command line and applies it to the game; returns a message for the player
//commands: select <name>, select <row> <col>, target <row> <col>, step (or an empty line)
std::string handleCommand(Game& game, const std::string& line) {
    std::istringstream in(line);
    std::string word;
    in >> word;

    if (word.empty() || word == "step") {
        return game.moveStep() ? "moved" : "no move: path finished or next cell occupied";
    }

    if (word == "select") {
        std::string first;
        in >> first;
        std::istringstream firstAsNumber(first);
        int row = 0;
        if (firstAsNumber >> row) {
            int col = 0;
            if (!(in >> col)) {
                return "error: usage: select <row> <col>";
            }
            if (game.selectCharacterAt(row, col)) {
                return "selected";
            }
            return "error: no character at that cell";
        }
        if (game.selectCharacterByName(first)) {
            return "selected " + first;
        }
        return "error: unknown character";
    }

    if (word == "target") {
        int row = 0;
        int col = 0;
        if (!(in >> row >> col)) {
            return "error: usage: target <row> <col>";
        }
        if (!game.selectTarget(row, col)) {
            return "error: cannot target that cell";
        }
        if (!game.planPath()) {
            return "error: no path to that cell";
        }
        return "path planned: " + std::to_string(game.getPathLength() - 1)
             + " steps, cost " + std::to_string(game.getPathCost());
    }

    return "error: unknown command";
}
//draws the map with each character's symbol in its cell, one row per line
std::string renderGame(const Game& game) {
    const Map& map = game.getMap();
    std::string out;
    for (int r = 0; r < map.getRows(); r++) {
        for (int c = 0; c < map.getCols(); c++) {
            char s = game.symbolAt(r, c);
            if (s == 0 && game.isOnRemainingPath(r, c)) {
                s = '*';
            }
            if (s == 0) {
                s = terrainSymbol(map.getTile(r, c));
            }
            out += s;
        }
        out += "\n";
    }
    return out;
}