#include "app.h"

static int int_order(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

void print_stats(Store *store) {
    int count = store->count;
    int sum_size = 0;
    int sum_uses = 0;
    int amount = count > 0 ? count : 1;
    int *sizes = (int *)malloc((size_t)amount * sizeof(int));
    if (sizes == NULL) {
        printf("STAT 0 0 0 0 0 0 0\n");
        return;
    }
    for (int i = 0; i < count; ++i) {
        sum_size += store->items[i].size;
        sum_uses += store->items[i].uses;
        sizes[i] = store->items[i].size;
    }
    qsort(sizes, (size_t)count, sizeof(int), int_order);
    int median = 0;
    if (count > 0) {
        median = sizes[(count - 1) / 2];
    }
    int average = count > 0 ? sum_size / count : 0;
    printf("STAT %d %d %d %d %d %d %d\n", count, sum_size, average, median,
        sum_uses, store_unique_languages(store), store_unique_tags(store));
    free(sizes);
}
