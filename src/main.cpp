#include <iostream>
#include <string>
#include "Console.h"
#include "Game.h"
#include "Level.h"
#include "Map.h"
#ifdef _WIN32
#include <conio.h>

//reads one command. On Windows, a space pressed on an empty line returns at once so it steps the
//character; otherwise keys are echoed until Enter. Returns true (the Windows reader always has input).
static bool readCommand(std::string& line) {
    line.clear();
    bool done = false;
    while (!done) {
        int key = _getch();
        if (key == 0 || key == 0xE0) {
            _getch(); //arrow and function keys send two codes; ignore both
        } else if (key == ' ' && line.empty()) {
            std::cout << "\n" << std::flush;
            done = true;
        } else if (key == '\r') {
            std::cout << "\n" << std::flush;
            done = true;
        } else if (key == '\b') {
            if (!line.empty()) {
                line.erase(line.size() - 1);
                std::cout << "\b \b" << std::flush;
            }
        } else {
            line += static_cast<char>(key);
            std::cout << static_cast<char>(key) << std::flush;
        }
    }
    return true;
}
#else
//reads one command up to Enter; returns false at end of input
static bool readCommand(std::string& line) {
    return static_cast<bool>(std::getline(std::cin, line));
}
#endif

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
//a space (Windows) or an empty line (Enter) moves the selected character one step; "quit" exits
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
    while (running && readCommand(line)) {
        if (line == "quit") {
            running = false;
        } else {
            std::cout << handleCommand(game, line) << "\n";
            std::cout << renderGame(game) << "\n";
        }
    }
    return 0;
}