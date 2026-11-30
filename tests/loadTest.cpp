#include <cstdio>
#include <fstream>
#include <iostream>
#include "Map.h"

//writes the given text to a file with the given name
void writeFile(const char* name, const char* text) {
    std::ofstream out(name);
    out << text;
}

//prints PASS or FAIL for one labeled check; returns 0 on pass, 1 on failure
int report(const char* label, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << label << "\n";
    return ok ? 0 : 1;
}

//tests a valid 2x2 file, a row length mismatch, and a missing file
//returns 0 if all checks pass, 1 otherwise
int main() {
    writeFile("tmp_good.txt", "^ \n~.\n");
    writeFile("tmp_bad.txt", "^ \n~\n");
    int failures = 0;

    Map good(1, 1);
    failures += report("valid file loads", good.loadFromFile("tmp_good.txt"));
    failures += report("size is 2x2", good.getRows() == 2 && good.getCols() == 2);
    failures += report("corner tiles read correctly",
        good.getTile(0, 0) == Terrain::HIGH_MOUNTAIN && good.getTile(1, 1) == Terrain::DESERT);

    Map bad(1, 1);
    failures += report("row length mismatch rejected", !bad.loadFromFile("tmp_bad.txt"));

    Map missing(1, 1);
    failures += report("missing file returns false", !missing.loadFromFile("no_such_file.txt"));

    std::remove("tmp_good.txt");
    std::remove("tmp_bad.txt");
    return failures == 0 ? 0 : 1;
}