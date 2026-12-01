#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include "Level.h"

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const std::string& label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//writes text to a file with the given name
void writeFile(const char* name, const char* text) {
    std::ofstream out(name);
    out << text;
}

//loads a level file into scratch variables; returns the result and the error text
bool tryLoad(const char* file, std::string& error) {
    std::string mapPath;
    int rows[4] = {0, 0, 0, 0};
    int cols[4] = {0, 0, 0, 0};
    return loadLevel(file, mapPath, rows, cols, error);
}

//checks a good level file and several malformed ones, including their error messages
//returns 0 if all checks pass, 1 otherwise
int main() {
    writeFile("tmp_level_good.txt", "map maps/map1.txt\nmonkey 1 1\nbird 1 0\nfish 3 3\nfrog 2 1\n");
    writeFile("tmp_level_unknown.txt", "map maps/map1.txt\ndragon 1 1\nbird 1 0\nfish 3 3\nfrog 2 1\n");
    writeFile("tmp_level_missing.txt", "map maps/map1.txt\nmonkey 1 1\nbird 1 0\nfish 3 3\n");
    writeFile("tmp_level_badcoord.txt", "map maps/map1.txt\nmonkey one 1\nbird 1 0\nfish 3 3\nfrog 2 1\n");
    writeFile("tmp_level_nomap.txt", "monkey 1 1\nbird 1 0\nfish 3 3\nfrog 2 1\n");

    int failures = 0;
    std::string error;
    std::string mapPath;
    int rows[4] = {0, 0, 0, 0};
    int cols[4] = {0, 0, 0, 0};

    failures += report("good level loads",
        loadLevel("tmp_level_good.txt", mapPath, rows, cols, error));
    failures += report("good level gives the map path", mapPath == "maps/map1.txt");
    failures += report("good level gives the monkey's cell", rows[0] == 1 && cols[0] == 1);
    failures += report("missing file rejected",
        !tryLoad("no_such_level.txt", error) && error == "cannot open no_such_level.txt");
    failures += report("unknown name rejected with line number",
        !tryLoad("tmp_level_unknown.txt", error) && error == "line 2: unknown name 'dragon'");
    failures += report("missing start cell rejected",
        !tryLoad("tmp_level_missing.txt", error) && error == "missing start cell for frog");
    failures += report("bad coordinate rejected with line number",
        !tryLoad("tmp_level_badcoord.txt", error) && error == "line 2: monkey needs a row and a column");
    failures += report("missing map line rejected",
        !tryLoad("tmp_level_nomap.txt", error) && error == "missing map line");

    std::remove("tmp_level_good.txt");
    std::remove("tmp_level_unknown.txt");
    std::remove("tmp_level_missing.txt");
    std::remove("tmp_level_badcoord.txt");
    std::remove("tmp_level_nomap.txt");
    return failures == 0 ? 0 : 1;
}