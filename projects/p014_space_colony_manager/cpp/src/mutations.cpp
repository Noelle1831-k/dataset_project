#include "app.hpp"

#include <algorithm>

using namespace std;

namespace scm {

static pair<long long, long long> build_cost(const string &kind) {
    if (kind == "HAB") {
        return {30, 10};
    }
    if (kind == "LAB") {
        return {40, 15};
    }
    if (kind == "MINE") {
        return {35, 20};
    }
    if (kind == "REACTOR") {
        return {45, 25};
    }
    return {25, 10};
}

static pair<long long, long long> upgrade_cost(const string &kind) {
    if (kind == "HAB") {
        return {20, 8};
    }
    if (kind == "LAB") {
        return {25, 10};
    }
    if (kind == "MINE") {
        return {20, 12};
    }
    if (kind == "REACTOR") {
        return {30, 15};
    }
    return {15, 8};
}

string build_structure(Colony &colony, const string &kind, vector<Colony> &stack) {
    if (static_cast<int>(colony.structures.size()) >= MAX_STRUCTURES) {
        return "ERR CAPACITY";
    }
    pair<long long, long long> cost = build_cost(kind);
    if (colony.credits < cost.first || colony.alloys < cost.second) {
        return "ERR FUNDS";
    }
    push_snapshot(stack, colony);
    colony.credits -= cost.first;
    colony.alloys -= cost.second;
    Structure item{colony.next_id, kind, 1};
    colony.next_id += 1;
    colony.structures.push_back(item);
    return "BUILT " + to_string(item.id) + " " + kind + " lvl=1 credits="
        + to_string(colony.credits) + " alloys=" + to_string(colony.alloys);
}

string upgrade_structure(Colony &colony, int id, vector<Colony> &stack) {
    Structure *item = lookup_structure(colony, id);
    if (item == nullptr) {
        return "ERR ID";
    }
    if (item->level >= MAX_LEVEL) {
        return "ERR LEVEL";
    }
    pair<long long, long long> cost = upgrade_cost(item->kind);
    cost.first *= item->level;
    cost.second *= item->level;
    if (colony.credits < cost.first || colony.alloys < cost.second) {
        return "ERR FUNDS";
    }
    push_snapshot(stack, colony);
    colony.credits -= cost.first;
    colony.alloys -= cost.second;
    item->level += 1;
    return "UPGRADED " + to_string(id) + " " + item->kind + " lvl="
        + to_string(item->level) + " credits=" + to_string(colony.credits)
        + " alloys=" + to_string(colony.alloys);
}

string demolish_structure(Colony &colony, int id, vector<Colony> &stack) {
    Structure *item = lookup_structure(colony, id);
    if (item == nullptr) {
        return "ERR ID";
    }
    string kind = item->kind;
    push_snapshot(stack, colony);
    long long credit_salvage = build_cost(kind).first / 2;
    long long alloy_salvage = build_cost(kind).second / 3;
    colony.credits += credit_salvage;
    colony.alloys += alloy_salvage;
    colony.structures.erase(
        remove_if(colony.structures.begin(), colony.structures.end(),
            [id](const Structure &entry) { return entry.id == id; }),
        colony.structures.end()
    );
    int capacity = colony.capacity();
    if (colony.pop > capacity) {
        colony.pop = capacity;
    }
    return "REMOVED " + to_string(id) + " " + kind + " salvage="
        + to_string(credit_salvage) + "c/" + to_string(alloy_salvage) + "a credits="
        + to_string(colony.credits) + " alloys=" + to_string(colony.alloys)
        + " capacity=" + to_string(capacity);
}

static bool simulate_tick(Colony &colony) {
    int upkeep = colony.total_levels();
    long long gain_alloys = 0;
    long long gain_energy = 0;
    long long gain_science = 0;
    long long gain_food = 0;
    for (const Structure &item : colony.structures) {
        long long output = structure_output(colony, item);
        if (item.kind == "MINE") {
            gain_alloys += output;
        } else if (item.kind == "REACTOR") {
            gain_energy += output;
        } else if (item.kind == "LAB") {
            gain_science += output;
        } else if (item.kind == "FARM") {
            gain_food += output;
        }
    }
    bool shortage = colony.energy + gain_energy < upkeep;
    long long divisor = shortage ? 2 : 1;
    colony.alloys += gain_alloys / divisor;
    colony.science += gain_science / divisor;
    colony.food += gain_food / divisor;
    colony.credits += colony.pop / 2 + 1;
    colony.turn += 1;
    if (shortage) {
        colony.energy = 0;
    } else {
        colony.energy += gain_energy - upkeep;
    }
    if (colony.food >= colony.pop) {
        colony.food -= colony.pop;
        if (colony.turn % 2 == 0 && colony.pop < colony.capacity()) {
            colony.pop += 1;
        }
    } else {
        colony.food = 0;
        if (colony.pop > 1) {
            colony.pop -= 1;
        }
    }
    return shortage;
}

string advance_colony(Colony &colony, int ticks, vector<Colony> &stack) {
    push_snapshot(stack, colony);
    int shortages = 0;
    for (int i = 0; i < ticks; i += 1) {
        if (simulate_tick(colony)) {
            shortages += 1;
        }
    }
    return "STEP turn=" + to_string(colony.turn) + " credits="
        + to_string(colony.credits) + " alloys=" + to_string(colony.alloys)
        + " energy=" + to_string(colony.energy) + " science="
        + to_string(colony.science) + " food=" + to_string(colony.food)
        + " pop=" + to_string(colony.pop) + "/" + to_string(colony.capacity())
        + " shortages=" + to_string(shortages);
}

}
