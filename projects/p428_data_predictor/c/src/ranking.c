#include "app.h"

long long squared_distance(const Row *row, int x1, int x2) {
    long long dx = row->x1 - x1;
    long long dy = row->x2 - x2;
    return dx * dx + dy * dy;
}

static int compare_neighbors(const void *left, const void *right) {
    const Neighbor *a = (const Neighbor *)left;
    const Neighbor *b = (const Neighbor *)right;
    if (a->distance < b->distance) {
        return -1;
    }
    if (a->distance > b->distance) {
        return 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

static int compare_targets(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int lower_median(const Neighbor *items, int count) {
    int *targets = (int *)malloc(sizeof(int) * (size_t)count);
    if (targets == NULL) {
        return 0;
    }
    for (int pos = 0; pos < count; ++pos) {
        targets[pos] = (int)items[pos].y;
    }
    qsort(targets, (size_t)count, sizeof(int), compare_targets);
    int value = targets[(count - 1) / 2];
    free(targets);
    return value;
}

void predict_command(Store *store, int k, int x1, int x2) {
    int count = store->len;
    if (count == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    Neighbor *items = (Neighbor *)malloc(sizeof(Neighbor) * (size_t)count);
    if (items == NULL) {
        printf("ERR STATE\n");
        return;
    }
    for (int pos = 0; pos < count; ++pos) {
        items[pos].id = store->rows[pos].id;
        items[pos].y = store->rows[pos].y;
        items[pos].distance = squared_distance(&store->rows[pos], x1, x2);
    }
    qsort(items, (size_t)count, sizeof(Neighbor), compare_neighbors);
    int limit = k < count ? k : count;
    int value = lower_median(items, limit);
    printf("OK pred=%d n=%d ids=", value, limit);
    for (int pos = 0; pos < limit; ++pos) {
        if (pos > 0) {
            printf(" ");
        }
        printf("%d", items[pos].id);
    }
    printf("\n");
    free(items);
}
