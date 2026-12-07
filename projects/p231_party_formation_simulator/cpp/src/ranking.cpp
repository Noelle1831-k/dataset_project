#include "app.hpp"

using namespace std;

static const int SYNERGY[ROLE_COUNT][ROLE_COUNT] = {
    {0, 6, 2, -3, 4},
    {6, 0, 3, 5, 7},
    {2, 3, 0, 4, -2},
    {-3, 5, 4, 0, 3},
    {4, 7, -2, 3, 0}
};
static const int COVER_BONUS = 25;
static const int DUP_PENALTY = 10;

int metricValue(const Hero &hero, const string &metric) {
    if (metric == "atk") {
        return hero.atk;
    }
    if (metric == "defn") {
        return hero.dfn;
    }
    if (metric == "util") {
        return hero.util;
    }
    return heroTotal(hero);
}

int popcount(int mask) {
    int count = 0;
    int bits = mask;
    while (bits > 0) {
        count += bits & 1;
        bits = bits >> 1;
    }
    return count;
}

Breakdown breakdown(const vector<Hero> &heroes) {
    Breakdown info;
    info.stats = 0;
    int mask = 0;
    int counts[ROLE_COUNT];
    for (int r = 0; r < ROLE_COUNT; r += 1) {
        counts[r] = 0;
    }
    for (size_t i = 0; i < heroes.size(); i += 1) {
        info.stats += heroTotal(heroes[i]);
        int idx = roleIndex(heroes[i].role);
        if (idx >= 0) {
            mask |= 1 << idx;
            counts[idx] += 1;
        }
    }
    info.synergy = 0;
    for (size_t i = 0; i < heroes.size(); i += 1) {
        int ri = roleIndex(heroes[i].role);
        for (size_t j = i + 1; j < heroes.size(); j += 1) {
            int rj = roleIndex(heroes[j].role);
            if (ri >= 0 && rj >= 0) {
                info.synergy += SYNERGY[ri][rj];
            }
        }
    }
    info.penalty = 0;
    for (int r = 0; r < ROLE_COUNT; r += 1) {
        int cnt = counts[r];
        if (cnt > 1) {
            info.penalty += cnt * (cnt - 1) / 2;
        }
    }
    info.distinct = popcount(mask);
    info.cover = COVER_BONUS * info.distinct;
    info.score = info.stats + info.cover + info.synergy - DUP_PENALTY * info.penalty;
    return info;
}

static bool betterIds(const vector<string> &candidate, const vector<string> &current) {
    for (size_t i = 0; i < candidate.size(); i += 1) {
        if (candidate[i] < current[i]) {
            return true;
        }
        if (candidate[i] > current[i]) {
            return false;
        }
    }
    return false;
}

bool bestFormation(const Store &store, int k, vector<string> &ids,
                   Breakdown &info) {
    vector<Hero> heroes = sortedHeroes(store);
    int n = (int)heroes.size();
    if (n < k) {
        return false;
    }
    bool found = false;
    int limit = 1 << n;
    for (int mask = 1; mask < limit; mask += 1) {
        if (popcount(mask) != k) {
            continue;
        }
        vector<Hero> chosen;
        for (int idx = 0; idx < n; idx += 1) {
            if (mask & (1 << idx)) {
                chosen.push_back(heroes[idx]);
            }
        }
        Breakdown current = breakdown(chosen);
        vector<string> currentIds;
        for (size_t i = 0; i < chosen.size(); i += 1) {
            currentIds.push_back(chosen[i].hid);
        }
        if (!found || current.score > info.score) {
            found = true;
            ids = currentIds;
            info = current;
        } else if (current.score == info.score && betterIds(currentIds, ids)) {
            ids = currentIds;
            info = current;
        }
    }
    return found;
}
