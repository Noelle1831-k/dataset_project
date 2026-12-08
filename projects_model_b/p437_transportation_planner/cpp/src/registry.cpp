#include "common.hpp"

using namespace std;
using namespace engine;

void engine::regInit(Registry &reg) {
    reg.routes.clear();
    reg.mode_counts.clear();
    for (const string &mode : domModes()) {
        reg.mode_counts[mode] = 0;
    }
}

bool engine::regHas(const Registry &reg, const string &rid) {
    return reg.routes.find(rid) != reg.routes.end();
}

const Route *engine::regFind(const Registry &reg, const string &rid) {
    auto found = reg.routes.find(rid);
    if (found == reg.routes.end()) {
        return nullptr;
    }
    return &found->second;
}

void engine::regAdd(Registry &reg, const Route &route) {
    reg.routes[route.rid] = route;
    reg.mode_counts[route.mode] += 1;
}

bool engine::regUpdate(Registry &reg, const string &rid, const string &field, i64 value) {
    auto found = reg.routes.find(rid);
    if (found == reg.routes.end()) {
        return false;
    }
    if (field == "dist") {
        found->second.dist_m = value;
    } else if (field == "dur") {
        found->second.dur_min = value;
    } else {
        found->second.cost_cents = value;
    }
    return true;
}

bool engine::regRemove(Registry &reg, const string &rid) {
    auto found = reg.routes.find(rid);
    if (found == reg.routes.end()) {
        return false;
    }
    reg.mode_counts[found->second.mode] -= 1;
    reg.routes.erase(found);
    return true;
}

vector<Route> engine::regOrdered(const Registry &reg) {
    vector<Route> rows;
    rows.reserve(reg.routes.size());
    for (const auto &entry : reg.routes) {
        rows.push_back(entry.second);
    }
    sort(rows.begin(), rows.end(), [](const Route &left, const Route &right) {
        return left.rid < right.rid;
    });
    return rows;
}

void engine::regTotals(const Registry &reg, i64 &dist, i64 &dur, i64 &cost) {
    dist = 0;
    dur = 0;
    cost = 0;
    for (const auto &entry : reg.routes) {
        dist += entry.second.dist_m;
        dur += entry.second.dur_min;
        cost += entry.second.cost_cents;
    }
}

Snapshot engine::regSnapshot(const Registry &reg) {
    Snapshot state;
    for (const auto &entry : reg.routes) {
        state[entry.first] = entry.second;
    }
    return state;
}

void engine::regRestore(Registry &reg, const Snapshot &snap) {
    regInit(reg);
    for (const auto &entry : snap) {
        Route route = entry.second;
        route.rid = entry.first;
        reg.routes[route.rid] = route;
        reg.mode_counts[route.mode] += 1;
    }
}

i64 engine::regModeCount(const Registry &reg, const string &mode) {
    auto found = reg.mode_counts.find(mode);
    if (found == reg.mode_counts.end()) {
        return 0;
    }
    return found->second;
}
