# Smart Route Finder — Project Report

## 1. Introduction
Smart Route Finder is a C++17 command-line application that models a road network as a weighted graph and finds routes between cities. It is designed to demonstrate how graph algorithms solve a practical navigation-style problem.

## 2. Problem statement
Given a set of cities and roads with non-negative distances, determine a route between a source and destination. Different route questions require different algorithms: minimum total distance, minimum number of roads, or simple reachability.

## 3. Objectives
1. Represent a road network efficiently using an adjacency list.
2. Implement Dijkstra and A* for weighted route search.
3. Implement BFS for minimum-hop routing and DFS for reachability.
4. Reconstruct and display the selected route.
5. Explain algorithmic complexity and trade-offs.

## 4. Technology stack
- Language: C++17
- Core structures: unordered_map, vector, queue, stack, priority_queue, unordered_set
- Build: GCC/Clang or CMake

## 5. System design
Each city is a vertex. Each road is an undirected weighted edge. The adjacency list stores each city's neighboring cities and road distances. City coordinates are used by the A* heuristic in the sample graph.

## 6. Algorithms
### Dijkstra
Maintains the best known distance from the source. A min-priority queue repeatedly selects the unprocessed city with the smallest tentative distance. Relaxation updates a neighbor when a shorter route is found. Correct for non-negative edge weights.

### A*
Ranks candidate cities by f(n) = g(n) + h(n), where g is the known path cost and h estimates the remaining distance. A* can reduce exploration when its heuristic is informative. The sample coordinates and distances are illustrative; a production heuristic must be admissible and consistent.

### BFS
Uses a FIFO queue and visits vertices by layers. It finds a path with the fewest edges in an unweighted interpretation of the network, not necessarily the shortest distance in kilometres.

### DFS
Uses a stack to explore reachable vertices and answers whether a route exists.

## 7. Complexity analysis
Let V be the number of vertices and E the number of edges:
- BFS: O(V + E) time, O(V) auxiliary space.
- DFS: O(V + E) time, O(V) auxiliary space.
- Dijkstra with a binary heap: O((V + E) log V) time, O(V + E) space including the graph.
- A*: worst-case exponential in search depth in general; actual work depends strongly on heuristic quality and graph structure.

## 8. Testing plan
Test at least:
- Source equals destination.
- Connected cities with a direct road.
- Connected cities where a multi-road path is shorter.
- Reachable cities with different hop counts.
- Unknown city input.
- A disconnected destination (add a test-only isolated city if extending the sample).
- Non-negative edge validation.

## 9. Limitations and future scope
Current road distances and coordinates are sample data. The project does not use live traffic, GPS, map APIs, or real-time closures. Future improvements can include file/database-backed maps, one-way roads, multiple route preferences, real map data, traffic weights, and a graphical interface.

## 10. Conclusion
The project demonstrates how graph modelling and classic search algorithms can be combined in a compact application. It also highlights why algorithm choice depends on the objective: weighted distance, hop count, or reachability.
