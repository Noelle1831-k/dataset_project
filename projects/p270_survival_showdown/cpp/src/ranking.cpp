#include "app.hpp"

using namespace std;

int compare_enemies(const Enemy &left, const Enemy &right) {
    if (left.bounty != right.bounty) {
        return left.bounty > right.bounty ? -1 : 1;
    }
    if (left.hp != right.hp) {
        return left.hp > right.hp ? -1 : 1;
    }
    if (left.eid < right.eid) {
        return -1;
    }
    if (left.eid > right.eid) {
        return 1;
    }
    return 0;
}

vector<Enemy> rank_enemies(const vector<Enemy> &items) {
    vector<Enemy> ordered = items;
    sort(ordered.begin(), ordered.end(), [](const Enemy &left, const Enemy &right) {
        return compare_enemies(left, right) < 0;
    });
    return ordered;
}

const Enemy *best_enemy(const vector<Enemy> &items) {
    const Enemy *best = nullptr;
    size_t index = 0;
    while (index < items.size()) {
        if (best == nullptr || compare_enemies(items[index], *best) < 0) {
            best = &items[index];
        }
        index += 1;
    }
    return best;
}

string top_ids(const vector<Enemy> &items, int k) {
    if (items.empty()) {
        return "-";
    }
    vector<Enemy> picked = rank_enemies(items);
    size_t stop = static_cast<size_t>(k) < picked.size() ? static_cast<size_t>(k) : picked.size();
    string joined = "";
    for (size_t pos = 0; pos < stop; pos += 1) {
        if (pos > 0) {
            joined += ",";
        }
        joined += picked[pos].eid;
    }
    return joined;
}

int top_bounty(const vector<Enemy> &items) {
    const Enemy *best = best_enemy(items);
    if (best == nullptr) {
        return 0;
    }
    return best->bounty;
}
