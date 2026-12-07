#include "app.hpp"

#include <algorithm>

using namespace std;

namespace urb {

static int total_heat(const vector<District> &nodes) {
    int total = 0;
    for (size_t i = 0; i < nodes.size(); i += 1) {
        total += nodes[i].heat;
    }
    return total;
}

static int total_crimes(const vector<District> &nodes) {
    int total = 0;
    for (size_t i = 0; i < nodes.size(); i += 1) {
        total += nodes[i].crimes;
    }
    return total;
}

static int total_crew(const vector<District> &nodes) {
    int count = 0;
    for (size_t i = 0; i < nodes.size(); i += 1) {
        count += nodes[i].crew;
    }
    return count;
}

static int mean_of(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

static int median_heat(const vector<District> &nodes) {
    if (nodes.empty()) {
        return 0;
    }
    vector<int> values;
    for (size_t i = 0; i < nodes.size(); i += 1) {
        values.push_back(nodes[i].heat);
    }
    sort(values.begin(), values.end());
    size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

static int max_level(const vector<District> &nodes) {
    int best = 0;
    for (size_t i = 0; i < nodes.size(); i += 1) {
        if (nodes[i].level > best) {
            best = nodes[i].level;
        }
    }
    return best;
}

string stats_line(const World &world) {
    vector<District> nodes = world.ordered();
    int heat = total_heat(nodes);
    int crimes = total_crimes(nodes);
    int crew = total_crew(nodes);
    int size = static_cast<int>(nodes.size());
    return "STATS " + to_string(size) + " " + to_string(heat) + " " + to_string(crimes) + " " +
           to_string(crew) + " " + to_string(mean_of(heat, size)) + " " +
           to_string(median_heat(nodes)) + " " + to_string(max_level(nodes));
}

string state_line(const World &world, const History &hist) {
    return "STATE " + to_string(world.size()) + " " + to_string(world.capacity) + " " +
           to_string(world.heatLimit) + " " + to_string(hist.depth()) + " " +
           to_string(world.tick);
}

}  // namespace urb
