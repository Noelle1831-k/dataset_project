#include "app.hpp"
using namespace std;

Totals collectTotals(const vector<ClassRec> &items) {
    Totals total{0, 0, 0};
    for (const ClassRec &rec : items) {
        total.power += rec.power;
        total.cost += rec.cost;
        total.synergy += rec.synergy;
    }
    return total;
}

long long averagePower(const vector<ClassRec> &items, long long total) {
    if (items.empty()) { return 0; }
    return total / static_cast<long long>(items.size());
}

const ClassRec *bestById(const vector<ClassRec> &items) {
    if (items.empty()) { return nullptr; }
    const ClassRec *best = &items[0];
    for (const ClassRec &rec : items) {
        long long left = rating(rec);
        long long right = rating(*best);
        if (left > right || (left == right && rec.id < best->id)) { best = &rec; }
    }
    return best;
}

string statsLine(const Store &store) {
    vector<ClassRec> items = store.ordered();
    Totals total = collectTotals(items);
    long long average = averagePower(items, total.power);
    const ClassRec *top = bestById(items);
    return "STATS classes=" + to_string(items.size()) +
        " roles=TANK:" + to_string(countRole(items, "TANK")) +
        " HEAL:" + to_string(countRole(items, "HEAL")) +
        " DPS:" + to_string(countRole(items, "DPS")) +
        " SUPPORT:" + to_string(countRole(items, "SUPPORT")) +
        " power=" + to_string(total.power) + " cost=" + to_string(total.cost) +
        " synergy=" + to_string(total.synergy) + " avg_power=" + to_string(average) +
        " top=" + (top == nullptr ? "NONE" : top->id);
}
