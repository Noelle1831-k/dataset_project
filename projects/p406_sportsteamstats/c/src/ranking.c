#include "app.h"

int rank_compare(const Game *left, const Game *right) {
    long long lp = game_points(left);
    long long rp = game_points(right);
    if (lp != rp) {
        return lp > rp ? -1 : 1;
    }
    if (left->goals != right->goals) {
        return left->goals > right->goals ? -1 : 1;
    }
    if (strcmp(left->team, right->team) != 0) {
        return strcmp(left->team, right->team) < 0 ? -1 : 1;
    }
    if (left->gid != right->gid) {
        return left->gid < right->gid ? -1 : 1;
    }
    return 0;
}

static int rank_qsort(const void *left, const void *right) {
    const Game *a = (const Game *)left;
    const Game *b = (const Game *)right;
    return rank_compare(a, b);
}

void rank_sort(Game *rows, int count) {
    qsort(rows, (size_t)count, sizeof(Game), rank_qsort);
}

int rank_top(Game *rows, int count, int k) {
    if (k <= 0 || count <= 0) {
        return 0;
    }
    rank_sort(rows, count);
    if (k > count) {
        return count;
    }
    return k;
}

char *rank_leader(Store *store, char *out, int cap) {
    int i = 0;
    int j = 0;
    char chosen[TEAM_LEN];
    long long best = -1;
    snprintf(chosen, TEAM_LEN, "%s", "");
    for (i = 0; i < store->count; i += 1) {
        const char *name = store->items[i].team;
        long long total = 0;
        int seen = 0;
        for (j = 0; j < i; j += 1) {
            if (strcmp(store->items[j].team, name) == 0) {
                seen = 1;
                break;
            }
        }
        if (seen) {
            continue;
        }
        for (j = 0; j < store->count; j += 1) {
            if (strcmp(store->items[j].team, name) == 0) {
                total += game_points(&store->items[j]);
            }
        }
        if (total > best) {
            best = total;
            snprintf(chosen, TEAM_LEN, "%s", name);
        } else if (total == best && chosen[0] != '\0' &&
                   strcmp(name, chosen) < 0) {
            snprintf(chosen, TEAM_LEN, "%s", name);
        }
    }
    snprintf(out, (size_t)cap, "%s", chosen[0] == '\0' ? "-" : chosen);
    return out;
}
