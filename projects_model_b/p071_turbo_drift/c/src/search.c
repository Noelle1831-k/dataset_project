#include "common.h"

static int rank_compare(const void *left_ptr, const void *right_ptr) {
    const RankRow *left = (const RankRow *)left_ptr;
    const RankRow *right = (const RankRow *)right_ptr;
    if (left->best != right->best) return left->best > right->best ? -1 : 1;
    if (left->total != right->total) return left->total > right->total ? -1 : 1;
    return strcmp(left->car, right->car);
}

int srch_leaderboard(const Registry *reg, int64_t limit, int64_t min_score,
                     const char *car_id, RankRow *rows) {
    int count = 0;
    for (int i = 0; i < reg->count; ++i) {
        const Car *car = &reg->cars[i];
        if (car_id != NULL && strcmp(car->id, car_id) != 0) continue;
        if (car->best < min_score) continue;
        rows[count].rank = 0;
        memcpy(rows[count].car, car->id, strlen(car->id) + 1);
        rows[count].best = car->best;
        rows[count].total = car->total;
        rows[count].runs = car->runs;
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), rank_compare);
    if (count > limit) count = (int)limit;
    for (int i = 0; i < count; ++i) rows[i].rank = i + 1;
    return count;
}
