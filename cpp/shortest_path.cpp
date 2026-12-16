#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Point { double x, y; };
struct Edge { int to; double weight; };
struct QueueItem { double priority, distance; int node; };
struct QueueCompare { bool operator()(const QueueItem& a, const QueueItem& b) const { return a.priority > b.priority; } };
struct Step { int current, from, to; double weight; bool relaxed; vector<int> state; vector<double> dist; string algorithm; };
struct PathResult { vector<int> route; double total; int explored; vector<Step> steps; };

const double INF = numeric_limits<double>::infinity();

string number(double value) {
    if (!isfinite(value)) return "null";
    ostringstream output;
    output << fixed << setprecision(2) << value;
    return output.str();
}

string integerArray(const vector<int>& values) {
    ostringstream output;
    output << "[";
    for (size_t index = 0; index < values.size(); ++index) {
        if (index > 0) output << ",";
        output << values[index];
    }
    output << "]";
    return output.str();
}

string distanceArray(const vector<double>& values) {
    ostringstream output;
    output << "[";
    for (size_t index = 0; index < values.size(); ++index) {
        if (index > 0) output << ",";
        output << number(values[index]);
    }
    output << "]";
    return output.str();
}

double heuristic(int node, int target, const vector<Point>& points, double scale) {
    return hypot(points[node].x - points[target].x, points[node].y - points[target].y) * scale;
}

PathResult searchPath(const string& algorithm, int source, int target, const vector<Point>& points, const vector<vector<Edge>>& graph, double heuristicScale) {
    const int nodeCount = points.size();
    vector<double> distance(nodeCount, INF);
    vector<int> previous(nodeCount, -1);
    vector<int> state(nodeCount, 0);
    priority_queue<QueueItem, vector<QueueItem>, QueueCompare> queue;

    distance[source] = 0;
    state[source] = 1;
    queue.push({0, 0, source});

    vector<Step> steps;
    int explored = 0;

    while (!queue.empty()) {
        QueueItem item = queue.top();
        queue.pop();

        if (item.distance > distance[item.node] + 1e-9 || state[item.node] == 2) continue;

        const int current = item.node;
        state[current] = 2;
        ++explored;

        if (current == target) {
            steps.push_back({current, -1, -1, 0, false, state, distance, algorithm});
            break;
        }

        for (const Edge& edge : graph[current]) {
            const double candidate = distance[current] + edge.weight;
            const bool relaxed = candidate + 1e-9 < distance[edge.to];

            if (relaxed) {
                distance[edge.to] = candidate;
                previous[edge.to] = current;
                state[edge.to] = 1;

                const double estimate = algorithm == "astar"
                    ? heuristic(edge.to, target, points, heuristicScale)
                    : 0;
                queue.push({candidate + estimate, candidate, edge.to});
            }

            steps.push_back({current, current, edge.to, edge.weight, relaxed, state, distance, algorithm});
        }
    }

    vector<int> route;
    if (isfinite(distance[target])) {
        for (int node = target; node != -1; node = previous[node]) route.push_back(node);
    }
    reverse(route.begin(), route.end());
    return {route, distance[target], explored, steps};
}

void printStep(const Step& step) {
    cout << "{\"algorithm\":\"" << step.algorithm
         << "\",\"current\":" << step.current << ",\"edge\":{";

    if (step.from >= 0) {
        cout << "\"from\":" << step.from
             << ",\"to\":" << step.to
             << ",\"weight\":" << number(step.weight);
    }

    cout << "},\"relaxed\":" << (step.relaxed ? "true" : "false")
         << ",\"condition\":\"dist[u] + peso < dist[v]\""
         << ",\"state\":" << integerArray(step.state)
         << ",\"distances\":" << distanceArray(step.dist) << "}";
}

void printPath(const PathResult& result) {
    cout << "{\"route\":" << integerArray(result.route)
         << ",\"totalTime\":" << number(result.total)
         << ",\"explored\":" << result.explored << ",\"steps\":[";

    for (size_t index = 0; index < result.steps.size(); ++index) {
        if (index > 0) cout << ",";
        printStep(result.steps[index]);
    }

    cout << "]}";
}

int main() {
    string mode;
    int source = 0, target = 0, nodeCount = 0, edgeCount = 0;
    if (!(cin >> mode >> source >> target >> nodeCount >> edgeCount) || nodeCount < 1) return 1;

    vector<Point> points(nodeCount);
    for (Point& point : points) cin >> point.x >> point.y;

    vector<vector<Edge>> graph(nodeCount);
    double heuristicScale = INF;

    for (int index = 0; index < edgeCount; ++index) {
        int from = 0, to = 0;
        double weight = 0;
        cin >> from >> to >> weight;
        graph[from].push_back({to, weight});
        graph[to].push_back({from, weight});

        const double geometricDistance = hypot(points[from].x - points[to].x, points[from].y - points[to].y);
        if (geometricDistance > 0) heuristicScale = min(heuristicScale, weight / geometricDistance);
    }

    if (!isfinite(heuristicScale)) heuristicScale = 0;

    PathResult dijkstra = searchPath("dijkstra", source, target, points, graph, heuristicScale);
    PathResult astar = searchPath("astar", source, target, points, graph, heuristicScale);
    const PathResult& selected = mode == "astar" ? astar : dijkstra;

    cout << "{\"mode\":\"" << mode
         << "\",\"route\":" << integerArray(selected.route)
         << ",\"totalTime\":" << number(selected.total)
         << ",\"explored\":" << selected.explored
         << ",\"dijkstraExplored\":" << dijkstra.explored
         << ",\"astarExplored\":" << astar.explored
         << ",\"dijkstra\":";
    printPath(dijkstra);
    cout << ",\"astar\":";
    printPath(astar);
    cout << ",\"steps\":[";

    if (mode == "compare") {
        bool firstStep = true;
        for (const Step& step : dijkstra.steps) { if (!firstStep) cout << ","; firstStep = false; printStep(step); }
        for (const Step& step : astar.steps) { if (!firstStep) cout << ","; firstStep = false; printStep(step); }
    } else {
        const vector<Step>& steps = mode == "astar" ? astar.steps : dijkstra.steps;
        for (size_t index = 0; index < steps.size(); ++index) { if (index > 0) cout << ","; printStep(steps[index]); }
    }

    cout << "]}";
}
