#include "app.hpp"

#include <algorithm>

using namespace std;

long long score_of(const Kingdom &realm) {
    return realm.gold + realm.food + realm.wood + realm.stone
        + 10 * realm.territory
        + 6 * realm.army()
        + 8 * realm.buildings()
        + 15 * realm.techs();
}

bool compare_realms(const Kingdom &a, const Kingdom &b) {
    long long score_a = score_of(a);
    long long score_b = score_of(b);
    if (score_a != score_b) {
        return score_a > score_b;
    }
    if (a.territory != b.territory) {
        return a.territory > b.territory;
    }
    if (a.army() != b.army()) {
        return a.army() > b.army();
    }
    return a.kid < b.kid;
}

vector<const Kingdom *> ranked(const Store &store) {
    vector<const Kingdom *> list;
    for (size_t i = 0; i < store.realms.size(); ++i) {
        list.push_back(&store.realms[i]);
    }
    sort(list.begin(), list.end(), [](const Kingdom *a, const Kingdom *b) {
        return compare_realms(*a, *b);
    });
    return list;
}

vector<string> rank_lines(const Store &store, long long limit) {
    vector<const Kingdom *> ordered = ranked(store);
    if (limit > (long long)ordered.size()) {
        limit = (long long)ordered.size();
    }
    vector<string> lines;
    for (long long i = 0; i < limit; ++i) {
        const Kingdom *realm = ordered[(size_t)i];
        lines.push_back("RANK " + to_string(i + 1) + " " + realm->kid + " "
                        + to_string(score_of(*realm)) + " "
                        + to_string(realm->territory));
    }
    lines.push_back("TOTAL " + to_string(limit));
    return lines;
}
