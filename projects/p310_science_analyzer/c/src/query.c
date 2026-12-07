#include "app.h"

static int count_metric(Store *store, const char *metric) {
    int count = 0;
    int i;
    for (i = 0; i < store->count; i++) {
        if (strcmp(store->items[i].metric, metric) == 0) {
            count++;
        }
    }
    return count;
}

void print_item_lines(Item **items, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("ITEM %s %lld\n", items[i]->ident, items[i]->value);
    }
}

void cmd_list(Store *store, const char *metric) {
    int total = count_metric(store, metric);
    if (total == 0) {
        printf("LIST 0\n");
        return;
    }
    Item *items[MAX_ITEMS];
    int count = store_for_metric(store, metric, items, MAX_ITEMS);
    ranking_sort_desc(items, count);
    printf("LIST %d\n", count);
    print_item_lines(items, count);
}
