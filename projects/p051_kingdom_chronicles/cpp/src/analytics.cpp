#include "app.hpp"

#include <algorithm>

using namespace std;

Totals summarize(const Store &store) {
    Totals totals;
    totals.gold = 0;
    totals.food = 0;
    totals.wood = 0;
    totals.stone = 0;
    totals.army = 0;
    totals.territory = 0;
    totals.score = 0;
    for (size_t i = 0; i < store.realms.size(); ++i) {
        const Kingdom &realm = store.realms[i];
        totals.gold += realm.gold;
        totals.food += realm.food;
        totals.wood += realm.wood;
        totals.stone += realm.stone;
        totals.army += realm.army();
        totals.territory += realm.territory;
        totals.score += score_of(realm);
    }
    return totals;
}

long long median_score(const Store &store) {
    if (store.realms.empty()) {
        return 0;
    }
    vector<long long> scores;
    for (size_t i = 0; i < store.realms.size(); ++i) {
        scores.push_back(score_of(store.realms[i]));
    }
    sort(scores.begin(), scores.end());
    size_t index = (scores.size() - 1) / 2;
    return scores[index];
}

string format_stats(const Store &store) {
    long long realms = store.count();
    if (realms == 0) {
        return "STATS kingdoms=0 gold=0 food=0 wood=0 stone=0 army=0 "
               "territory=0 avg=0 median=0 top=-";
    }
    Totals totals = summarize(store);
    long long average = totals.score / realms;
    vector<const Kingdom *> ordered = ranked(store);
    string leader = ordered[0]->kid;
    return "STATS kingdoms=" + to_string(realms)
        + " gold=" + to_string(totals.gold)
        + " food=" + to_string(totals.food)
        + " wood=" + to_string(totals.wood)
        + " stone=" + to_string(totals.stone)
        + " army=" + to_string(totals.army)
        + " territory=" + to_string(totals.territory)
        + " avg=" + to_string(average)
        + " median=" + to_string(median_score(store))
        + " top=" + leader;
}
