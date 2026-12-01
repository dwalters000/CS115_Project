#include <iostream>
#include <string>
#include "Console.h"
#include "Game.h"
#include "Level.h"
#include "Map.h"

//asks which level to play; returns the level file name, or an empty string if the answer is not 1, 2, or 3
static std::string askForLevel() {
    std::cout << "Select a level (1, 2, or 3): ";
    std::string answer;
    std::getline(std::cin, answer);
    if (answer == "1" || answer == "2" || answer == "3") {
        return "levels/level" + answer + ".txt";
    }
    return "";
}

//entry point: asks for a level, loads its map and start cells, and runs the command loop
//an empty line (Enter) moves the selected character one step; "quit" exits
int main() {
    std::string levelFile = askForLevel();
    if (levelFile.empty()) {
        std::cout << "error: choose 1, 2, or 3\n";
        return 1;
    }

    std::string mapPath;
    std::string error;
    int rows[4] = {0, 0, 0, 0};
    int cols[4] = {0, 0, 0, 0};
    if (!loadLevel(levelFile, mapPath, rows, cols, error)) {
        std::cout << "error: " << error << "\n";
        return 1;
    }

    Map map(1, 1);
    if (!map.loadFromFile(mapPath)) {
        std::cout << "error: could not load " << mapPath << "\n";
        return 1;
    }

    Game game(map);
    if (!game.placeCharacters(rows, cols)) {
        std::cout << "error: could not place characters\n";
        return 1;
    }
    std::cout << renderGame(game) << "\n";

    std::string line;
    bool running = true;
    while (running && std::getline(std::cin, line)) {
        if (line == "quit") {
            running = false;
        } else {
            std::cout << handleCommand(game, line) << "\n";
            std::cout << renderGame(game) << "\n";
        }
    }
    return 0;
}