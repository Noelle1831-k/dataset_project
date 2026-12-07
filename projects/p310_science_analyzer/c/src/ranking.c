#include "app.h"

static int compare_desc(const void *left, const void *right) {
    Item *a = *(Item *const *)left;
    Item *b = *(Item *const *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

static int compare_asc(const void *left, const void *right) {
    Item *a = *(Item *const *)left;
    Item *b = *(Item *const *)right;
    if (a->value != b->value) {
        return a->value < b->value ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

void ranking_sort_desc(Item **items, int count) {
    if (count > 1) {
        qsort(items, (size_t)count, sizeof(Item *), compare_desc);
    }
}

void ranking_sort_asc(Item **items, int count) {
    if (count > 1) {
        qsort(items, (size_t)count, sizeof(Item *), compare_asc);
    }
}

typedef struct {
    Item *item;
    long long deviation;
} DeviationItem;

static int compare_deviation(const void *left, const void *right) {
    const DeviationItem *a = (const DeviationItem *)left;
    const DeviationItem *b = (const DeviationItem *)right;
    if (a->deviation != b->deviation) {
        return a->deviation > b->deviation ? -1 : 1;
    }
    return strcmp(a->item->ident, b->item->ident);
}

void ranking_by_deviation(Item **items, int count, long long center) {
    DeviationItem ranked[MAX_ITEMS];
    int i;
    for (i = 0; i < count; i++) {
        ranked[i].item = items[i];
        long long difference = items[i]->value - center;
        ranked[i].deviation = difference < 0 ? -difference : difference;
    }
    if (count > 1) {
        qsort(ranked, (size_t)count, sizeof(DeviationItem), compare_deviation);
    }
    for (i = 0; i < count; i++) {
        items[i] = ranked[i].item;
    }
}

void cmd_rank(Store *store, const char *metric, long long count) {
    Item *items[MAX_ITEMS];
    int found = store_for_metric(store, metric, items, MAX_ITEMS);
    ranking_sort_desc(items, found);
    int chosen = found;
    if (count < (long long)found) {
        chosen = (int)count;
    }
    if (chosen < 0) {
        chosen = 0;
    }
    printf("RANK %d\n", chosen);
    print_item_lines(items, chosen);
}
