#include <iostream>
#include <string>
#include "Game.h"
#include "Level.h"
#include "Map.h"

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const std::string& label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//runs the monkey along a full route on each of the three levels and checks that it arrives
//returns 0 if all checks pass, 1 otherwise
int main() {
    const char* levelFiles[3] = {"levels/level1.txt", "levels/level2.txt", "levels/level3.txt"};
    int targetRows[3] = {1, 2, 1};
    int targetCols[3] = {4, 4, 4};
    int failures = 0;

    for (int i = 0; i < 3; i++) {
        std::string label = "level " + std::to_string(i + 1);
        std::string mapPath;
        std::string error;
        int rows[4] = {0, 0, 0, 0};
        int cols[4] = {0, 0, 0, 0};

        bool loaded = loadLevel(levelFiles[i], mapPath, rows, cols, error);
        Map map(1, 1);
        loaded = loaded && map.loadFromFile(mapPath);
        Game game(map);
        loaded = loaded && game.placeCharacters(rows, cols);
        failures += report(label + " loads and places", loaded);

        game.selectCharacterByName("monkey");
        game.selectTarget(targetRows[i], targetCols[i]);
        bool planned = game.planPath();
        int steps = 0;
        while (game.moveStep()) {
            steps++;
        }
        bool arrived = planned
                    && game.symbolAt(targetRows[i], targetCols[i]) == 'M'
                    && steps == game.getPathLength() - 1;
        failures += report(label + ": monkey reaches target", arrived);
    }

    return failures == 0 ? 0 : 1;
}