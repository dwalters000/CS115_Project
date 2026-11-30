#include <iostream>
#include "Map.h"

//tries to load one map file and prints PASS or FAIL
//returns 0 on pass, 1 on failure
int checkLoads(const char* path) {
    Map m(1, 1);
    bool ok = m.loadFromFile(path) && m.getRows() == 6 && m.getCols() == 10;
    std::cout << (ok ? "PASS " : "FAIL ") << path << "\n";
    return ok ? 0 : 1;
}

//checks that all three terrain maps load as 6x10 maps
//returns 0 if all pass, 1 otherwise
int main() {
    int failures = 0;
    failures += checkLoads("maps/map1.txt");
    failures += checkLoads("maps/map2.txt");
    failures += checkLoads("maps/map3.txt");
    return failures == 0 ? 0 : 1;
}
