#include <fstream>
#include <sstream>
#include <string>
#include "Level.h"

//names of the four characters, in index order; a level must give a start cell for each
static const char* levelNames[4] = {"monkey", "bird", "fish", "frog"};

//returns the index of a character name, or -1 if the name is unknown
static int indexOfName(const std::string& name) {
    int found = -1;
    for (int i = 0; i < 4; i++) {
        if (name == levelNames[i]) {
            found = i;
        }
    }
    return found;
}

//sets error to a message that names the line number
static void setLineError(std::string& error, int lineNumber, const std::string& message) {
    error = "line " + std::to_string(lineNumber) + ": " + message;
}

//loads a level file; returns false and sets error if the file is missing or malformed
bool loadLevel(const std::string& filename, std::string& mapPath,
               int startRows[4], int startCols[4], std::string& error) {
    std::ifstream in(filename.c_str());
    if (!in) {
        error = "cannot open " + filename;
        return false;
    }

    bool haveMap = false;
    bool seen[4] = {false, false, false, false};
    bool ok = true;
    int lineNumber = 0;
    std::string line;

    while (ok && std::getline(in, line)) {
        lineNumber++;
        std::istringstream words(line);
        std::string first;
        if (words >> first) {
            if (first == "map") {
                std::string path;
                if (haveMap) {
                    ok = false;
                    setLineError(error, lineNumber, "duplicate map line");
                } else if (!(words >> path)) {
                    ok = false;
                    setLineError(error, lineNumber, "map line needs a file path");
                } else {
                    mapPath = path;
                    haveMap = true;
                }
            } else {
                int index = indexOfName(first);
                int row = 0;
                int col = 0;
                if (index == -1) {
                    ok = false;
                    setLineError(error, lineNumber, "unknown name '" + first + "'");
                } else if (seen[index]) {
                    ok = false;
                    setLineError(error, lineNumber, "duplicate line for " + first);
                } else if (!(words >> row >> col)) {
                    ok = false;
                    setLineError(error, lineNumber, first + " needs a row and a column");
                } else {
                    startRows[index] = row;
                    startCols[index] = col;
                    seen[index] = true;
                }
            }
        }
    }

    if (!ok) {
        return false;
    }
    if (!haveMap) {
        error = "missing map line";
        return false;
    }
    for (int i = 0; i < 4; i++) {
        if (!seen[i]) {
            error = std::string("missing start cell for ") + levelNames[i];
            return false;
        }
    }
    return true;
}