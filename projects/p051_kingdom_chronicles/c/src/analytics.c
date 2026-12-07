#include "app.h"

static int compare_scores(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void summarize(const Store *store, Totals *totals) {
    memset(totals, 0, sizeof(Totals));
    for (int i = 0; i < store->count; i += 1) {
        const Kingdom *realm = &store->realms[i];
        totals->gold += realm->gold;
        totals->food += realm->food;
        totals->wood += realm->wood;
        totals->stone += realm->stone;
        totals->army += kingdom_army(realm);
        totals->territory += realm->territory;
        totals->score += score_of(realm);
    }
}

long long median_score(const Store *store) {
    long long scores[MAX_KINGDOMS];
    int count = store->count;
    if (count == 0) {
        return 0;
    }
    for (int i = 0; i < count; i += 1) {
        scores[i] = score_of(&store->realms[i]);
    }
    qsort(scores, (size_t)count, sizeof(scores[0]), compare_scores);
    return scores[(count - 1) / 2];
}

void format_stats(const Store *store, Lines *out) {
    long long kingdoms = store_count(store);
    if (kingdoms == 0) {
        lines_pushf(out, "STATS kingdoms=0 gold=0 food=0 wood=0 stone=0 "
                    "army=0 territory=0 avg=0 median=0 top=-");
        return;
    }
    Totals totals;
    summarize(store, &totals);
    long long average = totals.score / kingdoms;
    const Kingdom *ordered[MAX_KINGDOMS];
    ranked(store, ordered);
    lines_pushf(out, "STATS kingdoms=%lld gold=%lld food=%lld wood=%lld "
                "stone=%lld army=%lld territory=%lld avg=%lld median=%lld "
                "top=%s", kingdoms, totals.gold, totals.food, totals.wood,
                totals.stone, totals.army, totals.territory, average,
                median_score(store), ordered[0]->kid);
}
