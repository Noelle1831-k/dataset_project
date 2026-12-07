#include "app.h"

bool rank_better(const Item *a, const Item *b) {
    if (item_tonnage(a) != item_tonnage(b)) {
        return item_tonnage(a) > item_tonnage(b);
    }
    if (item_cost(a) != item_cost(b)) {
        return item_cost(a) > item_cost(b);
    }
    return a->item_id < b->item_id;
}

void print_top(const Store *store, int limit) {
    static Item ordered[MAX_ITEMS];
    int count = store->count;
    int index = 0;
    while (index < count) {
        ordered[index] = store->items[index];
        index += 1;
    }
    index = 1;
    while (index < count) {
        Item current = ordered[index];
        int pos = index - 1;
        while (pos >= 0 && rank_better(&current, &ordered[pos])) {
            ordered[pos + 1] = ordered[pos];
            pos -= 1;
        }
        ordered[pos + 1] = current;
        index += 1;
    }
    int bound = limit;
    if (bound > count) {
        bound = count;
    }
    if (bound <= 0) {
        printf("EMPTY\n");
        return;
    }
    index = 0;
    while (index < bound) {
        const Item *item = &ordered[index];
        printf("RANK %d %d %s %d\n",
               index + 1, item->item_id, item->name, item_tonnage(item));
        index += 1;
    }
}
