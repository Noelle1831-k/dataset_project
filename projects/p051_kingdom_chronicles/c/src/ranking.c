#include "app.h"

long long score_of(const Kingdom *realm) {
    long long wealth = realm->gold + realm->food + realm->wood + realm->stone;
    long long score = wealth + 10 * realm->territory;
    score += 6 * kingdom_army(realm);
    score += 8 * kingdom_buildings(realm);
    score += 15 * kingdom_techs(realm);
    return score;
}

int compare_realms(const void *left, const void *right) {
    const Kingdom *a = *(const Kingdom *const *)left;
    const Kingdom *b = *(const Kingdom *const *)right;
    long long score_a = score_of(a);
    long long score_b = score_of(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    if (a->territory != b->territory) {
        return a->territory > b->territory ? -1 : 1;
    }
    long long army_a = kingdom_army(a);
    long long army_b = kingdom_army(b);
    if (army_a != army_b) {
        return army_a > army_b ? -1 : 1;
    }
    return strcmp(a->kid, b->kid);
}

long long ranked(const Store *store, const Kingdom **out) {
    const Kingdom *ordered[MAX_KINGDOMS];
    int count = store->count;
    for (int i = 0; i < count; i += 1) {
        ordered[i] = &store->realms[i];
    }
    qsort(ordered, (size_t)count, sizeof(ordered[0]), compare_realms);
    for (int i = 0; i < count; i += 1) {
        out[i] = ordered[i];
    }
    return (long long)count;
}

void rank_lines(const Store *store, long long limit, Lines *out) {
    const Kingdom *ordered[MAX_KINGDOMS];
    long long count = ranked(store, ordered);
    long long take = limit;
    if (take > count) {
        take = count;
    }
    for (long long i = 0; i < take; i += 1) {
        const Kingdom *realm = ordered[i];
        lines_pushf(out, "RANK %lld %s %lld %lld", i + 1, realm->kid,
                    score_of(realm), realm->territory);
    }
    lines_pushf(out, "TOTAL %lld", take);
}
