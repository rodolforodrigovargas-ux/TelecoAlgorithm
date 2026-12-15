#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Step {
    std::string type, message;
    int node = -1, parent = -1, root = -1;
};

class DisjointSet {
public:
    std::vector<int> parent, sz;
    std::vector<Step> steps;

    explicit DisjointSet(int n) : parent(n), sz(n, 1) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }

    int findSet(int x) {
        int current = x;
        while (parent[current] != current) {
            steps.push_back({"visit", "Visitar nodo " + std::to_string(current), current, parent[current], -1});
            current = parent[current];
        }
        const int root = current;
        current = x;
        while (parent[current] != current) {
            const int next = parent[current];
            if (parent[current] != root) {
                steps.push_back({"compress", "Redirigir parent[" + std::to_string(current) + "] directamente a la raíz " + std::to_string(root), current, root, root});
                parent[current] = root;
            }
            current = next;
        }
        steps.push_back({"root", "La raíz encontrada es " + std::to_string(root), x, root, root});
        return root;
    }

    void unionSets(int u, int v) {
        const int ru = findSet(u), rv = findSet(v);
        if (ru == rv) {
            steps.push_back({"skip", "Ambos nodos ya pertenecen a la misma componente", u, ru, ru});
            return;
        }
        steps.push_back({"compare", "Comparar tamaños: " + std::to_string(sz[ru]) + " vs " + std::to_string(sz[rv]), u, ru, rv});
        int large = ru, small = rv;
        if (sz[large] < sz[small]) std::swap(large, small);
        steps.push_back({"merge", "Fusionar color del grupo menor " + std::to_string(small) + " al mayor " + std::to_string(large), small, large, large});
        parent[small] = large;
        sz[large] += sz[small];
    }
};

static void printArray(const std::vector<int>& values) {
    std::cout << "[";
    for (size_t i = 0; i < values.size(); ++i) std::cout << (i ? "," : "") << values[i];
    std::cout << "]";
}

int main() {
    int n = 0, operations = 0;
    if (!(std::cin >> n >> operations) || n < 1) return 1;
    DisjointSet dsu(n);
    for (int i = 0; i < operations; ++i) { int u, v; std::cin >> u >> v; if (u >= 0 && u < n && v >= 0 && v < n) dsu.unionSets(u, v); }
    std::string operation; int value = 0;
    std::cin >> operation >> value;
    bool percolates = false;
    if (operation == "union") { int other; std::cin >> other; dsu.unionSets(value, other); }
    else if (operation == "percolates") { int other; std::cin >> other; percolates = dsu.findSet(value) == dsu.findSet(other); }
    else if (operation == "find" && value >= 0 && value < n) dsu.findSet(value);

    int components = 0;
    for (int i = 0; i < n; ++i) if (dsu.parent[i] == i) ++components;
    std::cout << "{\"parent\":"; printArray(dsu.parent); std::cout << ",\"sz\":"; printArray(dsu.sz);
    std::cout << ",\"components\":" << components << ",\"percolates\":" << (percolates ? "true" : "false") << ",\"steps\":[";
    for (size_t i = 0; i < dsu.steps.size(); ++i) {
        const auto& s = dsu.steps[i];
        if (i) std::cout << ",";
        std::cout << "{\"type\":\"" << s.type << "\",\"message\":\"" << s.message << "\",\"node\":" << s.node << ",\"parent\":" << s.parent << ",\"root\":" << s.root << "}";
    }
    std::cout << "]}\n";
}
