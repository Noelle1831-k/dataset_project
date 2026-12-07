#include "app.hpp"

static bool pair_less(const pair<string, Territory> &a, const pair<string, Territory> &b) {
    if (a.second.power != b.second.power) {
        return a.second.power > b.second.power;
    }
    return a.first < b.first;
}

bool compare_power(const Territory &left, const Territory &right) {
    if (left.power != right.power) {
        return left.power > right.power;
    }
    return left.turn > right.turn;
}

vector<pair<string, Territory>> rank_territories(const World &world) {
    vector<pair<string, Territory>> pairs;
    for (map<string, Territory>::const_iterator it = world.items.begin(); it != world.items.end(); ++it) {
        pairs.push_back(make_pair(it->first, it->second));
    }
    sort(pairs.begin(), pairs.end(), pair_less);
    return pairs;
}

vector<pair<string, Territory>> top_territories(const World &world, int limit) {
    vector<pair<string, Territory>> ranked = rank_territories(world);
    vector<pair<string, Territory>> out;
    int i = 0;
    while (i < (int)ranked.size() && i < limit) {
        out.push_back(ranked[i]);
        i += 1;
    }
    return out;
}

pair<string, int> strongest_owner(const World &world) {
    string best = "";
    int best_total = 0;
    vector<string> owners = world.owners();
    for (size_t i = 0; i < owners.size(); i += 1) {
        int total = 0;
        for (map<string, Territory>::const_iterator it = world.items.begin(); it != world.items.end(); ++it) {
            if (it->second.owner == owners[i]) {
                total += it->second.power;
            }
        }
        if (best == "" || total > best_total) {
            best = owners[i];
            best_total = total;
        }
    }
    return make_pair(best, best_total);
}
