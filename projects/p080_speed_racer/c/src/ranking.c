#include "app.h"

typedef struct {
    long long score;
    const char *cid;
} RankRow;

static int compare_rank(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->score != b->score) {
        if (a->score > b->score) {
            return -1;
        }
        return 1;
    }
    return strcmp(a->cid, b->cid);
}

void ranking_report(const State *state) {
    RankRow rows[MAX_CARS];
    int count = 0;
    for (int i = 0; i < state->car_count; i += 1) {
        const Car *car = &state->cars[i];
        const Race *race = analytics_best_race(state, car->cid);
        if (race == NULL) {
            continue;
        }
        rows[count].score = analytics_score(race->total, car->mass);
        rows[count].cid = car->cid;
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(rows[0]), compare_rank);
    printf("RANK %d\n", count);
    int pos = 1;
    while (pos <= count) {
        printf("RANK %d %s %lld\n", pos, rows[pos - 1].cid, rows[pos - 1].score);
        pos += 1;
    }
}
