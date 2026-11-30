#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "Map.h"

//reads a whole file into a string
//returns the file contents
std::string readFile(const char* path) {
    std::ifstream in(path);
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}
//loads each map file, captures display() output, and compares it with the file
//returns 0 if every map matches, 1 otherwise
int main() {
    const char* paths[] = {"maps/map1.txt", "maps/map2.txt", "maps/map3.txt"};
    int failures = 0;
    for (int i = 0; i < 3; ++i) {
        Map m(1, 1);
        m.loadFromFile(paths[i]);
        std::stringstream captured;
        std::streambuf* old = std::cout.rdbuf(captured.rdbuf());
        m.display();
        std::cout.rdbuf(old);
        bool same = captured.str() == readFile(paths[i]);
        std::cout << (same ? "PASS " : "FAIL ") << paths[i] << "\n";
        failures += same ? 0 : 1;
    }
    return failures == 0 ? 0 : 1;
}
