#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Item *first = (const Item *)left;
    const Item *second = (const Item *)right;
    long long first_area = first->w * first->h;
    long long second_area = second->w * second->h;
    if (first_area != second_area) {
        return first_area > second_area ? -1 : 1;
    }
    if (first->y != second->y) {
        return first->y < second->y ? -1 : 1;
    }
    if (first->x != second->x) {
        return first->x < second->x ? -1 : 1;
    }
    return strcmp(first->id, second->id);
}

long long element_area(const Item *item) {
    return item->w * item->h;
}

int rank_summary(const Store *store, long long limit, RankRow *rows, int capacity) {
    if (limit <= 0) {
        return 0;
    }
    Item ordered[MAX_ITEMS];
    int count = store->count;
    if (count > MAX_ITEMS) {
        count = MAX_ITEMS;
    }
    int index = 0;
    while (index < count) {
        ordered[index] = store->items[index];
        index += 1;
    }
    qsort(ordered, (size_t)count, sizeof(Item), compare_rank);
    if (limit > (long long)count) {
        limit = (long long)count;
    }
    int rows_written = 0;
    while (rows_written < capacity && (long long)rows_written < limit) {
        RankRow *row = &rows[rows_written];
        row->rank = rows_written + 1;
        copy_text(row->id, ID_CAP, ordered[rows_written].id);
        row->area = element_area(&ordered[rows_written]);
        rows_written += 1;
    }
    return rows_written;
}
