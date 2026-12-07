#include "app.h"

static const int SYNERGY[ROLE_COUNT][ROLE_COUNT] = {
    {0, 6, 2, -3, 4},
    {6, 0, 3, 5, 7},
    {2, 3, 0, 4, -2},
    {-3, 5, 4, 0, 3},
    {4, 7, -2, 3, 0}
};
static const int COVER_BONUS = 25;
static const int DUP_PENALTY = 10;

int metric_value(const Hero *hero, const char *metric) {
    if (strcmp(metric, "atk") == 0) {
        return hero->atk;
    }
    if (strcmp(metric, "defn") == 0) {
        return hero->dfn;
    }
    if (strcmp(metric, "util") == 0) {
        return hero->util;
    }
    return hero_total(hero);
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

void breakdown(const Hero *heroes, int n, Breakdown *info) {
    info->stats = 0;
    int mask = 0;
    int counts[ROLE_COUNT];
    for (int r = 0; r < ROLE_COUNT; r += 1) {
        counts[r] = 0;
    }
    for (int i = 0; i < n; i += 1) {
        info->stats += hero_total(&heroes[i]);
        int idx = role_index(heroes[i].role);
        if (idx >= 0) {
            mask |= 1 << idx;
            counts[idx] += 1;
        }
    }
    info->synergy = 0;
    for (int i = 0; i < n; i += 1) {
        int ri = role_index(heroes[i].role);
        for (int j = i + 1; j < n; j += 1) {
            int rj = role_index(heroes[j].role);
            if (ri >= 0 && rj >= 0) {
                info->synergy += SYNERGY[ri][rj];
            }
        }
    }
    info->penalty = 0;
    for (int r = 0; r < ROLE_COUNT; r += 1) {
        int cnt = counts[r];
        if (cnt > 1) {
            info->penalty += cnt * (cnt - 1) / 2;
        }
    }
    info->distinct = popcount(mask);
    info->cover = COVER_BONUS * info->distinct;
    info->score = info->stats + info->cover + info->synergy - DUP_PENALTY * info->penalty;
}

static bool better_ids(char candidate[MAX_HEROES][TOKEN_CHARS], int count,
                       char current[MAX_HEROES][TOKEN_CHARS], int current_count) {
    int limit = count < current_count ? count : current_count;
    for (int i = 0; i < limit; i += 1) {
        int cmp = strcmp(candidate[i], current[i]);
        if (cmp < 0) {
            return true;
        }
        if (cmp > 0) {
            return false;
        }
    }
    return false;
}

bool best_formation(const Store *store, int k, char ids[MAX_HEROES][TOKEN_CHARS],
                    int *id_count, Breakdown *info) {
    Hero heroes[MAX_HEROES];
    int n = store_sorted(store, heroes);
    if (n < k) {
        return false;
    }
    bool found = false;
    int limit = 1 << n;
    for (int mask = 1; mask < limit; mask += 1) {
        if (popcount(mask) != k) {
            continue;
        }
        Hero chosen[MAX_HEROES];
        char current_ids[MAX_HEROES][TOKEN_CHARS];
        int chosen_count = 0;
        for (int idx = 0; idx < n; idx += 1) {
            if (mask & (1 << idx)) {
                chosen[chosen_count] = heroes[idx];
                strcpy(current_ids[chosen_count], heroes[idx].hid);
                chosen_count += 1;
            }
        }
        Breakdown current;
        breakdown(chosen, chosen_count, &current);
        bool take = false;
        if (!found) {
            take = true;
        } else if (current.score > info->score) {
            take = true;
        } else if (current.score == info->score) {
            take = better_ids(current_ids, chosen_count, ids, *id_count);
        }
        if (take) {
            found = true;
            *info = current;
            *id_count = chosen_count;
            for (int i = 0; i < chosen_count; i += 1) {
                strcpy(ids[i], current_ids[i]);
            }
        }
    }
    return found;
}
