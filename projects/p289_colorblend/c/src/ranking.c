#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const RankRow *first = (const RankRow *)left;
    const RankRow *second = (const RankRow *)right;
    if (first->score != second->score) {
        return first->score > second->score ? -1 : 1;
    }
    if (first->pos != second->pos) {
        return first->pos < second->pos ? -1 : 1;
    }
    return strcmp(first->sid, second->sid);
}

long long color_score(const Stop *stop) {
    long long weighted = 299LL * stop->r + 587LL * stop->g + 114LL * stop->b;
    return (weighted * (stop->a + 1)) / 256;
}

void ranked_stops(const Store *store, RankRow *rows, int *count) {
    for (int index = 0; index < store->count; index++) {
        const Stop *item = &store->items[index];
        rows[index].score = color_score(item);
        rows[index].pos = item->pos;
        snprintf(rows[index].sid, SID_CAP, "%s", item->sid);
    }
    qsort(rows, (size_t)store->count, sizeof(RankRow), compare_rank);
    *count = store->count;
}

const char *format_top(const Store *store, int count,
                       char *output, size_t capacity) {
    if (count < 1 || count > 50) {
        return "RANGE";
    }
    RankRow rows[MAX_STOPS];
    int total;
    ranked_stops(store, rows, &total);
    int size = count < total ? count : total;
    int used = snprintf(output, capacity, "OK TOP %d", size);
    for (int index = 0; index < size; index++) {
        if (used < 0 || (size_t)used >= capacity) {
            break;
        }
        used += snprintf(output + used, capacity - (size_t)used,
                         "\nRANK %d %s %lld", index + 1, rows[index].sid,
                         rows[index].score);
    }
    return NULL;
}
