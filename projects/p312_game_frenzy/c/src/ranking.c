#include "app.h"

static int rank_compare(const void *left, const void *right) {
    const Fighter *a = (const Fighter *)left;
    const Fighter *b = (const Fighter *)right;
    if (a->score > b->score) {
        return -1;
    }
    if (a->score < b->score) {
        return 1;
    }
    return strcmp(a->fid, b->fid);
}

long long best_score(const World *world) {
    long long best = 0;
    for (int i = 0; i < world->count; i += 1) {
        if (world->fighters[i].score > best) {
            best = world->fighters[i].score;
        }
    }
    return best;
}

void cmd_rank(World *world, long long limit, char *out) {
    Fighter rows[MAX_FIGHTERS];
    for (int i = 0; i < world->count; i += 1) {
        fighter_copy(&rows[i], &world->fighters[i]);
    }
    qsort(rows, (size_t)world->count, sizeof(rows[0]), rank_compare);
    int picked = 0;
    while (picked < world->count && (long long)picked < limit) {
        picked += 1;
    }
    if (picked == 0) {
        snprintf(out, OUT_SIZE, "OK RANK 0");
        return;
    }
    int used = snprintf(out, OUT_SIZE, "OK RANK %d", picked);
    for (int i = 0; i < picked; i += 1) {
        if (used < OUT_SIZE) {
            used += snprintf(out + used, (size_t)(OUT_SIZE - used),
                             " %s:%lld", rows[i].fid, rows[i].score);
        }
    }
}
