#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Step {
    string type;
    string message;
    int node = -1;
    int parent = -1;
    int root = -1;
};

class DisjointSet {
public:
    vector<int> parent;
    vector<int> size;
    vector<Step> steps;

    explicit DisjointSet(int nodes) : parent(nodes), size(nodes, 1) {
        for (int node = 0; node < nodes; ++node) parent[node] = node;
    }

    int findSet(int node) {
        int current = node;

        while (parent[current] != current) {
            steps.push_back({"visit", "Visitar nodo " + to_string(current), current, parent[current], -1});
            current = parent[current];
        }

        const int root = current;
        current = node;

        while (parent[current] != current) {
            const int next = parent[current];

            if (parent[current] != root) {
                steps.push_back({
                    "compress",
                    "Redirigir parent[" + to_string(current) + "] directamente a la raíz " + to_string(root),
                    current,
                    root,
                    root
                });
                parent[current] = root;
            }

            current = next;
        }

        steps.push_back({"root", "La raíz encontrada es " + to_string(root), node, root, root});
        return root;
    }

    void unionSets(int first, int second) {
        const int firstRoot = findSet(first);
        const int secondRoot = findSet(second);

        if (firstRoot == secondRoot) {
            steps.push_back({"skip", "Ambos nodos ya pertenecen a la misma componente", first, firstRoot, firstRoot});
            return;
        }

        steps.push_back({
            "compare",
            "Comparar tamaños: " + to_string(size[firstRoot]) + " vs " + to_string(size[secondRoot]),
            first,
            firstRoot,
            secondRoot
        });

        int larger = firstRoot;
        int smaller = secondRoot;
        if (size[larger] < size[smaller]) swap(larger, smaller);

        steps.push_back({
            "merge",
            "Fusionar color del grupo menor " + to_string(smaller) + " al mayor " + to_string(larger),
            smaller,
            larger,
            larger
        });

        parent[smaller] = larger;
        size[larger] += size[smaller];
    }
};

void printArray(const vector<int>& values) {
    cout << "[";
    for (size_t index = 0; index < values.size(); ++index) {
        if (index > 0) cout << ",";
        cout << values[index];
    }
    cout << "]";
}

int main() {
    int nodes = 0;
    int operations = 0;
    if (!(cin >> nodes >> operations) || nodes < 1) return 1;

    DisjointSet dsu(nodes);

    for (int operation = 0; operation < operations; ++operation) {
        int first = 0;
        int second = 0;
        cin >> first >> second;
        if (first >= 0 && first < nodes && second >= 0 && second < nodes) dsu.unionSets(first, second);
    }

    string operation;
    int value = 0;
    cin >> operation >> value;
    bool percolates = false;

    if (operation == "union") {
        int other = 0;
        cin >> other;
        dsu.unionSets(value, other);
    } else if (operation == "percolates") {
        int other = 0;
        cin >> other;
        percolates = dsu.findSet(value) == dsu.findSet(other);
    } else if (operation == "find" && value >= 0 && value < nodes) {
        dsu.findSet(value);
    }

    int components = 0;
    for (int node = 0; node < nodes; ++node) if (dsu.parent[node] == node) ++components;

    cout << "{\"parent\":";
    printArray(dsu.parent);
    cout << ",\"sz\":";
    printArray(dsu.size);
    cout << ",\"components\":" << components;
    cout << ",\"percolates\":" << (percolates ? "true" : "false");
    cout << ",\"steps\":[";

    for (size_t index = 0; index < dsu.steps.size(); ++index) {
        const Step& step = dsu.steps[index];
        if (index > 0) cout << ",";
        cout << "{\"type\":\"" << step.type
             << "\",\"message\":\"" << step.message
             << "\",\"node\":" << step.node
             << ",\"parent\":" << step.parent
             << ",\"root\":" << step.root << "}";
    }

    cout << "]}\n";
}
