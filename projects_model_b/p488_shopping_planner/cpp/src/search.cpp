#include "common.hpp"

using namespace std;
using namespace engine;

vector<Item> engine::filterItems(const vector<Item> &rows, const string &cat,
                                 i64 low, i64 high) {
    vector<Item> kept;
    for (const Item &item : rows) {
        if (!cat.empty() && item.cat != cat) {
            continue;
        }
        if (item.priority < low || item.priority > high) {
            continue;
        }
        kept.push_back(item);
    }
    sort(kept.begin(), kept.end(), [](const Item &left, const Item &right) {
        if (left.priority != right.priority) {
            return left.priority > right.priority;
        }
        return left.id < right.id;
    });
    return kept;
}

PlanResult engine::planCandidates(const vector<Item> &rows, i64 budget) {
    vector<Item> ranked = rows;
    sort(ranked.begin(), ranked.end(), [](const Item &left, const Item &right) {
        if (left.efficiency() != right.efficiency()) {
            return left.efficiency() > right.efficiency();
        }
        if (left.value() != right.value()) {
            return left.value() > right.value();
        }
        return left.id < right.id;
    });
    PlanResult result;
    for (const Item &item : ranked) {
        i64 cost = item.spend();
        if (result.spend + cost > budget) {
            continue;
        }
        result.selected.push_back(item);
        result.spend += cost;
        result.value += item.value();
    }
    return result;
}

vector<string> engine::topValueIds(const vector<Item> &rows, size_t limit) {
    vector<Item> ranked = rows;
    sort(ranked.begin(), ranked.end(), [](const Item &left, const Item &right) {
        if (left.value() != right.value()) {
            return left.value() > right.value();
        }
        return left.id < right.id;
    });
    vector<string> ids;
    for (size_t index = 0; index < ranked.size() && index < limit; index += 1) {
        ids.push_back(ranked[index].id);
    }
    return ids;
}
