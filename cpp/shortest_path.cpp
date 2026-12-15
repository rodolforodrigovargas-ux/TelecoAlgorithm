#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <string>
#include <vector>

struct Point { double x, y; };
struct Edge { int to; double weight; };
struct QueueItem { double priority, distance; int node; };
struct QueueCompare { bool operator()(const QueueItem& a, const QueueItem& b) const { return a.priority > b.priority; } };
struct Step { int current; int from; int to; double weight; bool relaxed; std::vector<int> state; std::vector<double> dist; std::string algorithm; };
struct PathResult { std::vector<int> route; double total; int explored; std::vector<Step> steps; };

static const double INF = std::numeric_limits<double>::infinity();
static std::string num(double value) { if (!std::isfinite(value)) return "null"; std::ostringstream out; out << std::fixed << std::setprecision(2) << value; return out.str(); }
static std::string ints(const std::vector<int>& values) { std::ostringstream out; out << "["; for (size_t i = 0; i < values.size(); ++i) out << (i ? "," : "") << values[i]; out << "]"; return out.str(); }
static std::string distances(const std::vector<double>& values) { std::ostringstream out; out << "["; for (size_t i = 0; i < values.size(); ++i) out << (i ? "," : "") << num(values[i]); out << "]"; return out.str(); }

static double heuristic(int node, int target, const std::vector<Point>& points, double scale) {
    return std::hypot(points[node].x - points[target].x, points[node].y - points[target].y) * scale;
}

static PathResult searchPath(const std::string& algorithm, int source, int target, const std::vector<Point>& points, const std::vector<std::vector<Edge>>& graph, double heuristicScale) {
    const int n = static_cast<int>(points.size());
    std::vector<double> dist(n, INF); std::vector<int> previous(n, -1), state(n, 0);
    std::priority_queue<QueueItem, std::vector<QueueItem>, QueueCompare> queue;
    dist[source] = 0; state[source] = 1; queue.push({0, 0, source});
    std::vector<Step> steps; int explored = 0;
    while (!queue.empty()) {
        QueueItem item = queue.top(); queue.pop();
        if (item.distance > dist[item.node] + 1e-9 || state[item.node] == 2) continue;
        const int u = item.node; state[u] = 2; ++explored;
        if (u == target) { steps.push_back({u, -1, -1, 0, false, state, dist, algorithm}); break; }
        for (const Edge& edge : graph[u]) {
            const double candidate = dist[u] + edge.weight;
            const bool relaxed = candidate + 1e-9 < dist[edge.to];
            if (relaxed) { dist[edge.to] = candidate; previous[edge.to] = u; state[edge.to] = 1; queue.push({candidate + (algorithm == "astar" ? heuristic(edge.to, target, points, heuristicScale) : 0), candidate, edge.to}); }
            steps.push_back({u, u, edge.to, edge.weight, relaxed, state, dist, algorithm});
        }
    }
    std::vector<int> route;
    if (std::isfinite(dist[target])) for (int node = target; node != -1; node = previous[node]) route.push_back(node);
    std::reverse(route.begin(), route.end());
    return {route, dist[target], explored, steps};
}

static void printStep(const Step& step) {
    std::cout << "{\"algorithm\":\"" << step.algorithm << "\",\"current\":" << step.current << ",\"edge\":{";
    if (step.from >= 0) std::cout << "\"from\":" << step.from << ",\"to\":" << step.to << ",\"weight\":" << num(step.weight);
    std::cout << "},\"relaxed\":" << (step.relaxed ? "true" : "false") << ",\"condition\":\"dist[u] + peso < dist[v]\",\"state\":" << ints(step.state) << ",\"distances\":" << distances(step.dist) << "}";
}

static void printPath(const PathResult& result) {
    std::cout << "{\"route\":" << ints(result.route) << ",\"totalTime\":" << num(result.total) << ",\"explored\":" << result.explored << ",\"steps\":[";
    for (size_t i = 0; i < result.steps.size(); ++i) { if (i) std::cout << ","; printStep(result.steps[i]); }
    std::cout << "]}";
}

int main() {
    std::string mode; int source = 0, target = 0, n = 0, m = 0;
    if (!(std::cin >> mode >> source >> target >> n >> m) || n < 1) return 1;
    std::vector<Point> points(n); for (Point& point : points) std::cin >> point.x >> point.y;
    std::vector<std::vector<Edge>> graph(n); double heuristicScale = INF;
    for (int i = 0; i < m; ++i) { int from, to; double weight; std::cin >> from >> to >> weight; graph[from].push_back({to, weight}); graph[to].push_back({from, weight}); const double geometric = std::hypot(points[from].x - points[to].x, points[from].y - points[to].y); if (geometric > 0) heuristicScale = std::min(heuristicScale, weight / geometric); }
    if (!std::isfinite(heuristicScale)) heuristicScale = 0;
    PathResult dijkstra = searchPath("dijkstra", source, target, points, graph, heuristicScale);
    PathResult astar = searchPath("astar", source, target, points, graph, heuristicScale);
    const PathResult& selected = mode == "astar" ? astar : dijkstra;
    std::cout << "{\"mode\":\"" << mode << "\",\"route\":" << ints(selected.route) << ",\"totalTime\":" << num(selected.total) << ",\"explored\":" << selected.explored << ",\"dijkstraExplored\":" << dijkstra.explored << ",\"astarExplored\":" << astar.explored << ",\"dijkstra\":";
    printPath(dijkstra); std::cout << ",\"astar\":"; printPath(astar); std::cout << ",\"steps\":[";
    if (mode == "compare") {
        bool first = true;
        for (const Step& item : dijkstra.steps) { if (!first) std::cout << ","; first = false; printStep(item); }
        for (const Step& item : astar.steps) { if (!first) std::cout << ","; first = false; printStep(item); }
    } else {
        const std::vector<Step>* steps = mode == "astar" ? &astar.steps : &dijkstra.steps;
        for (size_t i = 0; i < steps->size(); ++i) { if (i) std::cout << ","; printStep((*steps)[i]); }
    }
    std::cout << "]}";
}
