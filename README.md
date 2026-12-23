# Smart Route Finder (C++17)

A command-line route-planning project that demonstrates practical use of graph data structures and algorithms.

## Features
- Weighted, undirected road network represented with an adjacency list.
- Dijkstra's algorithm for the shortest route when every road has a non-negative distance.
- A* search using straight-line distance as an admissible heuristic (coordinates are illustrative).
- BFS for minimum-hop routes (ignores road weights).
- DFS reachability check.
- Route reconstruction, total-distance reporting, and input validation.
- Sample network and repeatable build/run instructions.

## DSA concepts
Graph, adjacency list, priority queue / min-heap, hash map, BFS, DFS, Dijkstra, A*, path reconstruction, greedy best-first expansion.

## Requirements
- C++17 compiler (GCC 9+, Clang 10+, or a recent MSVC)
- CMake 3.16+ (optional; direct compile command is also provided)

## Build
```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/main.cpp -o smart_route_finder
```

## Run
```bash
./smart_route_finder
```
On Windows:
```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/main.cpp -o smart_route_finder.exe
.\smart_route_finder.exe
```

Choose an algorithm, then enter source and destination city names. Use the sample city names shown in the menu:
`Vadodara`, `Ahmedabad`, `Surat`, `Anand`, `Bharuch`, `Rajkot`, `Mumbai`, `Udaipur`.

## Example
```text
Algorithm: 1
Source: Vadodara
Destination: Mumbai
Shortest route: Vadodara -> Bharuch -> Surat -> Mumbai
Total distance: 430 km
```
(The sample distances are fictional demonstration data, not live navigation data.)

## Complexity
Let V be the number of cities and E the number of roads.
- BFS / DFS: O(V + E)
- Dijkstra with a binary heap: O((V + E) log V)
- A*: worst-case exponential in search depth in general; practical performance depends on heuristic quality. With this graph representation, each expansion uses adjacency-list neighbors.
- Space: O(V + E) for the graph; O(V) additional search state for BFS/DFS/Dijkstra/A*.

## Design notes
- All road weights are non-negative.
- A* uses Euclidean distance between illustrative coordinates, scaled to the same units as road weights. In a real deployment, coordinates and heuristic scaling must be calibrated so the heuristic never overestimates the remaining road distance.
- This is an educational prototype. It does not connect to live maps, traffic, GPS, or booking services.

## Resume bullet (edit to match your actual work)
**Smart Route Finder | C++17, Graphs, Dijkstra, A*, BFS, DFS, Priority Queue**
- Built a C++ route-planning application using an adjacency-list graph to model a weighted road network.
- Implemented Dijkstra and A* for weighted shortest-path search, plus BFS/DFS for hop-based routing and reachability.
- Added path reconstruction, input validation, and complexity-focused documentation; analyzed shortest-path runtime as O((V+E) log V) for Dijkstra with a binary heap.

Only claim features you have personally built, tested, and can explain in an interview.
