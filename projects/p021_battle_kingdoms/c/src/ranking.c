#include "app.h"

static char RANKED[8192];

int ranking_compare(const Kingdom *left, const Kingdom *right) {
    ll score_left = kingdom_score(left);
    ll score_right = kingdom_score(right);
    if (score_left != score_right) {
        return score_left > score_right ? -1 : 1;
    }
    if (left->army != right->army) {
        return left->army > right->army ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static int pointer_compare(const void *left, const void *right) {
    const Kingdom *first = *(const Kingdom *const *)left;
    const Kingdom *second = *(const Kingdom *const *)right;
    return ranking_compare(first, second);
}

const char *ranking_rank(const Store *store, ll limit) {
    if (limit < 1) {
        return "ERR ARG";
    }
    const Kingdom *pool[MAX_KINGDOMS];
    int count = 0;
    for (int index = 0; index < store->count; index += 1) {
        const Kingdom *kingdom = &store->items[index];
        if (kingdom->alive) {
            pool[count] = kingdom;
            count += 1;
        }
    }
    if (count == 0) {
        return "RANK 0";
    }
    qsort(pool, (size_t)count, sizeof(pool[0]), pointer_compare);
    int offset = 0;
    ll position = 1;
    for (int index = 0; index < count; index += 1) {
        if (position > limit) {
            break;
        }
        offset += snprintf(RANKED + offset, sizeof(RANKED) - (size_t)offset,
                           "%sRANK %lld %s %lld %lld", index == 0 ? "" : "\n", position,
                           pool[index]->id, kingdom_score(pool[index]), pool[index]->army);
        position += 1;
    }
    return RANKED;
}

const Kingdom *ranking_leader(const Store *store) {
    const Kingdom *best = NULL;
    for (int index = 0; index < store->count; index += 1) {
        const Kingdom *kingdom = &store->items[index];
        if (!kingdom->alive) {
            continue;
        }
        if (best == NULL || ranking_compare(kingdom, best) < 0) {
            best = kingdom;
        }
    }
    return best;
}
