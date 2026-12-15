#include <algorithm>
#include <iostream>
#include <sstream>
#include <vector>

struct Antenna { int pos; std::vector<int> covered; };
struct CheckResult { bool feasible; std::vector<Antenna> antennas; std::vector<int> uncovered; };

static std::string intArray(const std::vector<int>& values) {
    std::ostringstream out; out << "[";
    for (size_t i = 0; i < values.size(); ++i) out << (i ? "," : "") << values[i];
    out << "]"; return out.str();
}

static CheckResult check(int radius, const std::vector<int>& homes, int maxAntennas) {
    std::vector<Antenna> antennas;
    int i = 0;
    while (i < static_cast<int>(homes.size()) && static_cast<int>(antennas.size()) < maxAntennas) {
        const int start = homes[i];
        Antenna antenna{start + radius, {}};
        while (i < static_cast<int>(homes.size()) && homes[i] <= start + 2 * radius) antenna.covered.push_back(i++);
        antennas.push_back(antenna);
    }
    std::vector<int> uncovered;
    while (i < static_cast<int>(homes.size())) uncovered.push_back(i++);
    return {uncovered.empty(), antennas, uncovered};
}

static void printAntennas(std::ostream& out, const std::vector<Antenna>& antennas, int radius) {
    out << "[";
    for (size_t i = 0; i < antennas.size(); ++i) {
        if (i) out << ",";
        const Antenna& antenna = antennas[i];
        out << "{\"pos\":" << antenna.pos << ",\"start\":" << antenna.pos - radius << ",\"end\":" << antenna.pos + radius << ",\"covered\":" << intArray(antenna.covered) << "}";
    }
    out << "]";
}

int main() {
    int K = 0, N = 0;
    if (!(std::cin >> K >> N) || K < 1 || N < 1) return 1;
    std::vector<int> homes(N);
    for (int& home : homes) std::cin >> home;
    std::sort(homes.begin(), homes.end());

    int low = 0, high = (homes.back() - homes.front()) / 2;
    std::ostringstream steps;
    steps << "[";
    bool firstStep = true;
    auto appendStep = [&](int stepLow, int stepHigh, int mid, const CheckResult& result, const char* decision) {
        if (!firstStep) steps << ",";
        firstStep = false;
        steps << "{\"low\":" << stepLow << ",\"high\":" << stepHigh << ",\"mid\":" << mid << ",\"success\":" << (result.feasible ? "true" : "false") << ",\"decision\":\"" << decision << "\",\"antennas\":";
        printAntennas(steps, result.antennas, mid);
        steps << ",\"uncovered\":" << intArray(result.uncovered) << "}";
    };

    while (low < high) {
        const int mid = low + (high - low) / 2;
        const CheckResult result = check(mid, homes, K);
        if (result.feasible) { appendStep(low, high, mid, result, "high = mid"); high = mid; }
        else { appendStep(low, high, mid, result, "low = mid + 1"); low = mid + 1; }
    }

    const CheckResult finalResult = check(low, homes, K);
    appendStep(low, low, low, finalResult, "radio mínimo encontrado");
    steps << "]";
    std::cout << "{\"optimalRadius\":" << low << ",\"antennas\":";
    printAntennas(std::cout, finalResult.antennas, low);
    std::cout << ",\"steps\":" << steps.str() << "}\n";
}
