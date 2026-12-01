#include <iostream>
#include <string>
#include "Console.h"
#include "Game.h"
#include "Map.h"

//entry point: loads the first map, places the characters, and runs the command loop
//an empty line (Enter) moves the selected character one step; "quit" exits
int main() {
    Map map(1, 1);
    if (!map.loadFromFile("maps/map1.txt")) {
        std::cout << "error: could not load maps/map1.txt\n";
        return 1;
    }

    Game game(map);
    int rows[4] = {1, 1, 3, 2};
    int cols[4] = {1, 0, 3, 1};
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