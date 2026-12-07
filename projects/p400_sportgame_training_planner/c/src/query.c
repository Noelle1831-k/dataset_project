#include "app.h"

int collect_matches(const Store *store, int min_cost, Item *out) {
    int count = 0;
    int index = 0;
    while (index < store->count) {
        const Item *item = &store->items[index];
        if (item_cost(item) < min_cost) {
            index += 1;
            continue;
        }
        out[count] = *item;
        count += 1;
        index += 1;
    }
    return count;
}

void print_list(const Store *store, int min_cost) {
    static Item picked[MAX_ITEMS];
    int count = collect_matches(store, min_cost, picked);
    if (count == 0) {
        printf("EMPTY\n");
        return;
    }
    int index = 0;
    while (index < count) {
        const Item *item = &picked[index];
        printf("ITEM %d %s %d %d %d %d\n",
               item->item_id, item->name, item->sets, item->reps,
               item->load, item_cost(item));
        index += 1;
    }
}
