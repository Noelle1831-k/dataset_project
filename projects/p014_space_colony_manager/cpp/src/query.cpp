#include "app.hpp"

using namespace std;

namespace scm {

vector<Structure> filter_structures(const Colony &colony, const string &kind) {
    if (kind.empty() || kind == "ALL") {
        return colony.structures;
    }
    vector<Structure> result;
    for (const Structure &item : colony.structures) {
        if (item.kind == kind) {
            result.push_back(item);
        }
    }
    return result;
}

map<string, int> type_counts(const Colony &colony) {
    map<string, int> counts;
    counts["HAB"] = 0;
    counts["LAB"] = 0;
    counts["MINE"] = 0;
    counts["REACTOR"] = 0;
    counts["FARM"] = 0;
    for (const Structure &item : colony.structures) {
        counts[item.kind] += 1;
    }
    return counts;
}

pair<int, int> level_extremes(const vector<Structure> &items) {
    if (items.empty()) {
        return {0, 0};
    }
    int low = items[0].level;
    int high = items[0].level;
    for (const Structure &item : items) {
        if (item.level < low) {
            low = item.level;
        }
        if (item.level > high) {
            high = item.level;
        }
    }
    return {low, high};
}

int level_total(const vector<Structure> &items) {
    int total = 0;
    for (const Structure &item : items) {
        total += item.level;
    }
    return total;
}

}
