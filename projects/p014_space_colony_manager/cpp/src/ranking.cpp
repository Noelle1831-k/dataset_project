#include "app.hpp"

#include <algorithm>

using namespace std;

namespace scm {

long long structure_output(const Colony &colony, const Structure &item) {
    long long base = 0;
    if (item.kind == "LAB") {
        base = 2;
    } else if (item.kind == "MINE") {
        base = 2;
    } else if (item.kind == "REACTOR") {
        base = 3;
    } else if (item.kind == "FARM") {
        base = 3;
    }
    long long bonus = 0;
    if (colony.planet == "MARS" && item.kind == "MINE") {
        bonus = 2;
    } else if (colony.planet == "EUROPA" && item.kind == "LAB") {
        bonus = 2;
    } else if (colony.planet == "TITAN" && item.kind == "REACTOR") {
        bonus = 2;
    }
    return (base + bonus) * item.level;
}

vector<Structure> rank_structures(const Colony &colony, const string &kind) {
    vector<Structure> items = filter_structures(colony, kind);
    sort(items.begin(), items.end(), [&colony](const Structure &left, const Structure &right) {
        if (left.level != right.level) {
            return left.level > right.level;
        }
        long long left_output = structure_output(colony, left);
        long long right_output = structure_output(colony, right);
        if (left_output != right_output) {
            return left_output > right_output;
        }
        return left.id < right.id;
    });
    return items;
}

}
