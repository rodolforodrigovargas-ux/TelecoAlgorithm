#include <algorithm>
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

struct Antenna {
    int position;
    vector<int> covered;
};

struct CheckResult {
    bool feasible;
    vector<Antenna> antennas;
    vector<int> uncovered;
};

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

CheckResult check(int radius, const vector<int>& homes, int maxAntennas) {
    vector<Antenna> antennas;
    int home = 0;

    while (home < homes.size() && antennas.size() < maxAntennas) {
        const int firstHome = homes[home];
        Antenna antenna{firstHome + radius, {}};

        while (home < homes.size() && homes[home] <= firstHome + 2 * radius) {
            antenna.covered.push_back(home);
            ++home;
        }

        antennas.push_back(antenna);
    }

    vector<int> uncovered;
    while (home < homes.size()) {
        uncovered.push_back(home);
        ++home;
    }

    return {uncovered.empty(), antennas, uncovered};
}

void printAntennas(ostream& output, const vector<Antenna>& antennas, int radius) {
    output << "[";

    for (size_t index = 0; index < antennas.size(); ++index) {
        if (index > 0) output << ",";

        const Antenna& antenna = antennas[index];
        output << "{\"pos\":" << antenna.position
               << ",\"start\":" << antenna.position - radius
               << ",\"end\":" << antenna.position + radius
               << ",\"covered\":" << integerArray(antenna.covered) << "}";
    }

    output << "]";
}

int main() {
    int maxAntennas = 0;
    int homeCount = 0;

    if (!(cin >> maxAntennas >> homeCount) || maxAntennas < 1 || homeCount < 1) return 1;

    vector<int> homes(homeCount);
    for (int& home : homes) cin >> home;
    sort(homes.begin(), homes.end());

    int low = 0;
    int high = (homes.back() - homes.front()) / 2;
    ostringstream steps;
    steps << "[";
    bool firstStep = true;

    auto appendStep = [&](int stepLow, int stepHigh, int middle, const CheckResult& result, const char* decision) {
        if (!firstStep) steps << ",";
        firstStep = false;

        steps << "{\"low\":" << stepLow
              << ",\"high\":" << stepHigh
              << ",\"mid\":" << middle
              << ",\"success\":" << (result.feasible ? "true" : "false")
              << ",\"decision\":\"" << decision << "\",\"antennas\":";
        printAntennas(steps, result.antennas, middle);
        steps << ",\"uncovered\":" << integerArray(result.uncovered) << "}";
    };

    while (low < high) {
        const int middle = low + (high - low) / 2;
        const CheckResult result = check(middle, homes, maxAntennas);

        if (result.feasible) {
            appendStep(low, high, middle, result, "high = mid");
            high = middle;
        } else {
            appendStep(low, high, middle, result, "low = mid + 1");
            low = middle + 1;
        }
    }

    const CheckResult finalResult = check(low, homes, maxAntennas);
    appendStep(low, low, low, finalResult, "radio minimo encontrado");
    steps << "]";

    cout << "{\"optimalRadius\":" << low << ",\"antennas\":";
    printAntennas(cout, finalResult.antennas, low);
    cout << ",\"steps\":" << steps.str() << "}\n";
}
