#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

struct Point {
    double x{};
    double y{};
};

struct Edge {
    string to;
    double distance;
};

struct PathResult {
    bool found = false;
    double cost = numeric_limits<double>::infinity();
    vector<string> path;
};

class Graph {
private:
    unordered_map<string, vector<Edge>> adj;
    unordered_map<string, Point> coordinates;

    static vector<string> reconstruct(
        const string& source,
        const string& destination,
        const unordered_map<string, string>& parent
    ) {
        vector<string> path;
        string current = destination;

        while (true) {
            path.push_back(current);
            if (current == source) break;

            auto it = parent.find(current);
            if (it == parent.end()) return {};
            current = it->second;
        }

        reverse(path.begin(), path.end());
        return path;
    }

    double heuristic(const string& a, const string& b) const {
        const Point p = coordinates.at(a);
        const Point q = coordinates.at(b);
        return hypot(p.x - q.x, p.y - q.y);
    }

public:
    void addCity(const string& name, Point point) {
        adj[name];
        coordinates[name] = point;
    }

    void addRoad(const string& a, const string& b, double distance) {
        if (distance < 0) throw invalid_argument("Road distance cannot be negative.");
        if (!adj.count(a) || !adj.count(b))
            throw invalid_argument("Both cities must be added before a road.");
        adj[a].push_back({b, distance});
        adj[b].push_back({a, distance});
    }

    bool hasCity(const string& city) const {
        return adj.count(city) != 0;
    }

    vector<string> cityNames() const {
        vector<string> names;
        for (const auto& item : adj) names.push_back(item.first);
        sort(names.begin(), names.end());
        return names;
    }

    PathResult dijkstra(const string& source, const string& destination) const {
        using State = pair<double, string>;
        priority_queue<State, vector<State>, greater<State>> pq;
        unordered_map<string, double> dist;
        unordered_map<string, string> parent;

        for (const auto& item : adj)
            dist[item.first] = numeric_limits<double>::infinity();

        dist[source] = 0.0;
        pq.push({0.0, source});

        while (!pq.empty()) {
            auto top = pq.top();
            double currentDistance = top.first;
            string city = top.second;
            pq.pop();

            if (currentDistance > dist[city]) continue;
            if (city == destination) break;

            for (const Edge& edge : adj.at(city)) {
                double candidate = currentDistance + edge.distance;
                if (candidate < dist[edge.to]) {
                    dist[edge.to] = candidate;
                    parent[edge.to] = city;
                    pq.push({candidate, edge.to});
                }
            }
        }

        if (!isfinite(dist[destination])) return {};
        return {true, dist[destination], reconstruct(source, destination, parent)};
    }

    PathResult aStar(const string& source, const string& destination) const {
        using State = pair<double, string>;
        priority_queue<State, vector<State>, greater<State>> open;
        unordered_map<string, double> gScore;
        unordered_map<string, string> parent;

        for (const auto& item : adj)
            gScore[item.first] = numeric_limits<double>::infinity();

        gScore[source] = 0.0;
        open.push({heuristic(source, destination), source});

        while (!open.empty()) {
            string city = open.top().second;
            open.pop();

            if (city == destination) {
                return {true, gScore[city], reconstruct(source, destination, parent)};
            }

            for (const Edge& edge : adj.at(city)) {
                double tentative = gScore[city] + edge.distance;
                if (tentative < gScore[edge.to]) {
                    gScore[edge.to] = tentative;
                    parent[edge.to] = city;
                    double fScore = tentative + heuristic(edge.to, destination);
                    open.push({fScore, edge.to});
                }
            }
        }
        return {};
    }

    PathResult bfs(const string& source, const string& destination) const {
        queue<string> q;
        unordered_set<string> visited;
        unordered_map<string, string> parent;

        q.push(source);
        visited.insert(source);

        while (!q.empty()) {
            string city = q.front();
            q.pop();
            if (city == destination) break;

            for (const Edge& edge : adj.at(city)) {
                if (visited.insert(edge.to).second) {
                    parent[edge.to] = city;
                    q.push(edge.to);
                }
            }
        }

        if (!visited.count(destination)) return {};
        auto path = reconstruct(source, destination, parent);
        return {true, static_cast<double>(path.size() - 1), path};
    }

    bool dfsReachable(const string& source, const string& destination) const {
        vector<string> stack{source};
        unordered_set<string> visited;

        while (!stack.empty()) {
            string city = stack.back();
            stack.pop_back();
            if (city == destination) return true;
            if (!visited.insert(city).second) continue;

            for (const Edge& edge : adj.at(city)) {
                if (!visited.count(edge.to)) stack.push_back(edge.to);
            }
        }
        return false;
    }
};

void printResult(const PathResult& result, const string& unit) {
    if (!result.found) {
        cout << "No route found.\\n";
        return;
    }

    cout << "Route: ";
    for (size_t i = 0; i < result.path.size(); ++i) {
        if (i) cout << " -> ";
        cout << result.path[i];
    }
    cout << "\\nCost: " << fixed << setprecision(1) << result.cost << " " << unit << "\\n";
}

Graph buildSampleGraph() {
    Graph graph;
    graph.addCity("Vadodara", {0, 0});
    graph.addCity("Ahmedabad", {-1, 2});
    graph.addCity("Surat", {1, -3});
    graph.addCity("Anand", {-0.5, 0.5});
    graph.addCity("Bharuch", {0.5, -1.5});
    graph.addCity("Rajkot", {-3, -1});
    graph.addCity("Mumbai", {2, -7});
    graph.addCity("Udaipur", {-2, 4});

    graph.addRoad("Vadodara", "Ahmedabad", 110);
    graph.addRoad("Vadodara", "Anand", 45);
    graph.addRoad("Anand", "Ahmedabad", 65);
    graph.addRoad("Vadodara", "Bharuch", 75);
    graph.addRoad("Bharuch", "Surat", 55);
    graph.addRoad("Vadodara", "Surat", 150);
    graph.addRoad("Ahmedabad", "Rajkot", 215);
    graph.addRoad("Ahmedabad", "Udaipur", 260);
    graph.addRoad("Surat", "Mumbai", 250);
    graph.addRoad("Bharuch", "Mumbai", 330);
    graph.addRoad("Rajkot", "Surat", 310);

    return graph;
}

int main() {
    Graph graph = buildSampleGraph();

    cout << "====================================\\n";
    cout << "        SMART ROUTE FINDER          \\n";
    cout << "====================================\\n";
    cout << "Available cities: ";
    auto cities = graph.cityNames();
    for (size_t i = 0; i < cities.size(); ++i) {
        if (i) cout << ", ";
        cout << cities[i];
    }

    cout << "\\n\\nChoose algorithm:\\n";
    cout << "1. Dijkstra (minimum distance)\\n";
    cout << "2. A* (heuristic shortest-path search)\\n";
    cout << "3. BFS (minimum number of roads)\\n";
    cout << "4. DFS (check connectivity)\\n";
    cout << "Choice: ";

    int choice;
    if (!(cin >> choice) || choice < 1 || choice > 4) {
        cerr << "Invalid algorithm choice.\\n";
        return 1;
    }

    string source, destination;
    cout << "Source city: ";
    cin >> ws;
    getline(cin, source);
    cout << "Destination city: ";
    getline(cin, destination);

    if (!graph.hasCity(source) || !graph.hasCity(destination)) {
        cerr << "Unknown city. Please use a city from the list.\\n";
        return 1;
    }

    cout << "\\n";
    if (choice == 1) {
        cout << "Dijkstra result\\n";
        printResult(graph.dijkstra(source, destination), "km");
    } else if (choice == 2) {
        cout << "A* result\\n";
        printResult(graph.aStar(source, destination), "km");
    } else if (choice == 3) {
        cout << "BFS result (cost is number of roads, not km)\\n";
        printResult(graph.bfs(source, destination), "hops");
    } else {
        cout << (graph.dfsReachable(source, destination)
            ? "A route exists between these cities.\\n"
            : "No route exists between these cities.\\n");
    }

    return 0;
}
