#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const RankRow *first = (const RankRow *)left;
    const RankRow *second = (const RankRow *)right;
    if (first->value > second->value) {
        return -1;
    }
    if (first->value < second->value) {
        return 1;
    }
    if (first->athlete.id < second->athlete.id) {
        return -1;
    }
    if (first->athlete.id > second->athlete.id) {
        return 1;
    }
    return 0;
}

int ranking_top(const Store *store, int limit, int metric, RankRow *rows,
                int max_rows) {
    int count = 0;
    int index = 0;
    while (index < store->count && count < max_rows) {
        rows[count].athlete = store->athletes[index];
        rows[count].value = metric_value(&store->athletes[index], metric);
        count += 1;
        index += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rank);
    if (limit < count) {
        count = limit;
    }
    return count;
}

int rank_of(const Store *store, int athlete_id, int metric) {
    RankRow rows[CAPACITY];
    int count = ranking_top(store, CAPACITY, metric, rows, CAPACITY);
    int position = 0;
    while (position < count) {
        if (rows[position].athlete.id == athlete_id) {
            return position + 1;
        }
        position += 1;
    }
    return 0;
}
