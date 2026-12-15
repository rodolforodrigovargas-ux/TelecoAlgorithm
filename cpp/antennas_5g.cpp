#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

struct Antenna { double pos; std::vector<int> covered; };
struct CheckResult { bool feasible; std::vector<Antenna> antennas; std::vector<int> uncovered; };

static std::string number(double value) { std::ostringstream out; out << std::fixed << std::setprecision(4) << value; return out.str(); }
static std::string intArray(const std::vector<int>& values) { std::ostringstream out; out << "["; for (size_t i = 0; i < values.size(); ++i) out << (i ? "," : "") << values[i]; out << "]"; return out.str(); }

static CheckResult check(double radius, const std::vector<double>& homes, int maxAntennas) {
    std::vector<Antenna> antennas;
    int i = 0;
    while (i < static_cast<int>(homes.size()) && static_cast<int>(antennas.size()) < maxAntennas) {
        const double start = homes[i];
        const double position = start + radius;
        Antenna antenna{position, {}};
        while (i < static_cast<int>(homes.size()) && homes[i] <= start + 2.0 * radius + 1e-9) antenna.covered.push_back(i++);
        antennas.push_back(antenna);
    }
    std::vector<int> uncovered;
    while (i < static_cast<int>(homes.size())) uncovered.push_back(i++);
    return {uncovered.empty() && static_cast<int>(antennas.size()) <= maxAntennas, antennas, uncovered};
}

static void printAntennaArray(std::ostream& out, const std::vector<Antenna>& antennas, double radius) {
    out << "[";
    for (size_t i = 0; i < antennas.size(); ++i) {
        if (i) out << ",";
        const Antenna& antenna = antennas[i];
        out << "{\"pos\":" << number(antenna.pos) << ",\"start\":" << number(antenna.pos - radius) << ",\"end\":" << number(antenna.pos + radius) << ",\"covered\":" << intArray(antenna.covered) << "}";
    }
    out << "]";
}

int main() {
    int K = 0, N = 0;
    if (!(std::cin >> K >> N) || K < 1 || N < 1) return 1;
    std::vector<double> homes(N);
    for (double& home : homes) std::cin >> home;
    std::sort(homes.begin(), homes.end());

    double low = 0.0, high = (homes.back() - homes.front()) / 2.0;
    std::ostringstream steps;
    steps << "[";
    int iteration = 0;
    while ((high - low > 0.05 || iteration < 14) && iteration < 18) {
        const double mid = (low + high) / 2.0;
        const CheckResult result = check(mid, homes, K);
        if (iteration++) steps << ",";
        steps << "{\"low\":" << number(low) << ",\"high\":" << number(high) << ",\"mid\":" << number(mid) << ",\"success\":" << (result.feasible ? "true" : "false") << ",\"decision\":\"" << (result.feasible ? "high = mid" : "low = mid") << "\",\"antennas\":";
        printAntennaArray(steps, result.antennas, mid);
        steps << ",\"uncovered\":" << intArray(result.uncovered) << "}";
        if (result.feasible) high = mid; else low = mid;
    }
    steps << "]";
    const CheckResult finalResult = check(high, homes, K);
    std::cout << "{\"optimalRadius\":" << number(high) << ",\"antennas\":";
    printAntennaArray(std::cout, finalResult.antennas, high);
    std::cout << ",\"steps\":" << steps.str() << "}\n";
}
