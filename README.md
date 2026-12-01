# CSci 115 Fall 2026: Shortest-Path

## Authors

- Yim Hlub Nathan Yang
- Dustin Walters

## Contents

- `include/` and `src/`
- `Terrain`: the five terrain types, their console symbols, and the move-cost table.
- `Map`: the terrain grid, loading from a text file, display, and graph building.
- `Character`: the base class and the Monkey, Bird, Fish, and Frog classes.
- `Graph`: a weighted directed graph stored as an adjacency matrix.
- `PriorityQueue`: a min-heap of vertices keyed by distance.
- `Dijkstra`: shortest paths from one source, plus path reconstruction.
- `FloydWarshall`: all-pairs shortest paths, used to check Dijkstra's results.
- `Game`: character placement, selection, target choice, path planning, and movement.
- `Console`: command handling and drawing the map.
- `Level`: loading level files.
- `main.cpp`: the entry point. It asks for a level and runs the command loop.
- `maps/`: three terrain files (`map1.txt`, `map2.txt`, `map3.txt`).
- `levels/`: three level files (`level1.txt`, `level2.txt`, `level3.txt`). Each one names a map and places the four characters.
- `tests/`: test programs for each part (see Tests below).
- `Makefile`: builds `game.exe`.

## Building

With MinGW on Windows, from the project folder in PowerShell:

```
mingw32-make
```

This builds `game.exe` with `-Wall -Wextra -std=c++11`. To rebuild from scratch:

```
mingw32-make clean
mingw32-make
```

## Running

```
.\game.exe (Windows) or ./game.exe (Linux or Mac)
```

The program asks for a level: type `1`, `2`, or `3`.

## Controls

The map prints with row 0 at the top and column 0 at the left. Type one command per line:

- `select monkey`, `select bird`, `select fish`, or `select frog` selects a character by name.
- `select <row> <col>` selects the character standing at that cell.
- `target <row> <col>` sets the target and plans the shortest path for the selected character. The path is shown with `*` on each cell still ahead. Cells held by other characters are avoided, and a target that can't be reached is reported as an error.
- Press Space on Windows to step at once, or press Enter on an empty line (or type `step`) on any system.
- `quit` exits the program.

Enter is used instead of the space bar so the program works in any console.

## Map symbols

| Symbol | Meaning |
|---|---|
| `M` `B` `F` `G` | Monkey, bird, fish, frog |
| `^` | High mountain |
| (space) | Plain |
| `"` | Forest |
| `.` | Desert |
| `~` | Ocean |
| `*` | Remaining cells of the planned path |

## Characters

| Character | Can enter |
|---|---|
| Monkey | Plain, forest, desert (not mountain or ocean) |
| Bird | Everything except desert |
| Fish | Ocean only |
| Frog | Everything except mountain and desert |

## Movement costs

Moving from one terrain to a neighbouring terrain costs the value in this table (row is the terrain you leave, column is the terrain you enter):

| From \ To | High Mountain | Plain | Forest | Desert | Ocean |
|---|---|---|---|---|---|
| High Mountain | 2 | 1 | 1 | 1 | 10 |
| Plain | 5 | 1 | 3 | 2 | 2 |
| Forest | 6 | 2 | 3 | 2 | 5 |
| Desert | 10 | 2 | 3 | 2 | 3 |
| Ocean | 10 | 3 | 3 | 3 | 1 |

Characters move up, down, left, and right, one cell at a time.

## Map files

A map file holds one row of terrain symbols per line, all rows the same length. Use the symbols in the table above. Each file ends with a newline.

## Level files

A level file has a `map` line, then one line for each of the four characters. The map path is relative to the project folder.

```
map maps/map1.txt
monkey 1 1
bird 1 0
fish 3 3
frog 2 1
```

- Each name (`monkey`, `bird`, `fish`, `frog`) must appear exactly once, with a row and a column.
- Blank lines are ignored.
- The program reports a malformed level with its line number, for example `error: line 2: unknown name 'dragon'`.

## Tests

Each test program prints `PASS` or `FAIL` for each check and exits with 0 if all checks pass. Build one with its source files, for example:

```
g++ -Wall -Wextra -std=c++11 -Iinclude tests/pathTest.cpp src/Game.cpp src/Dijkstra.cpp src/PriorityQueue.cpp src/Map.cpp src/Character.cpp src/Terrain.cpp src/Graph.cpp -o path_test.exe
.\path_test.exe
```

| Test | Covers |
|---|---|
| `terrainTest.cpp` | Terrain symbols |
| `mapTest.cpp`, `loadTest.cpp`, `displayTest.cpp`, `mapFilesTest.cpp` | Map size, tiles, loading, and display matching the files |
| `graphTest.cpp`, `buildGraphTest.cpp` | Graph edges and building a character's graph |
| `priorityQueueTest.cpp` | Priority queue order and decrease-key |
| `dijkstraTest.cpp`, `lab11Test.cpp` | Shortest paths, unreachable vertices, and the lab 11 example |
| `crossCheckTest.cpp` | Dijkstra matches Floyd-Warshall on random graphs |
| `characterTest.cpp` | Character symbols, entry rules, and move costs |
| `gameTest.cpp`, `pathTest.cpp` | Placement, selection, target rules, planning, and movement |
| `highlightTest.cpp`, `consoleTest.cpp` | Path highlighting and the command handler |
| `levelTest.cpp` | Level file loading and malformed-file errors |
| `routeTest.cpp` | A full route on each level |