#include "app.h"

void cmd_query(Store *store, int argc, char **argv, char *out, size_t cap) {
    if (argc != 3) {
        out_append(out, cap, "ERR ARG");
        return;
    }
    int only = -1;
    if (strcmp(argv[0], "ALL") != 0) {
        only = field_index(argv[0]);
        if (only < 0) {
            out_append(out, cap, "ERR FIELD");
            return;
        }
    }
    int minimum = 0;
    int maximum = 0;
    if (!parse_bounded(argv[1], 0, 100, &minimum) ||
        !parse_bounded(argv[2], 0, 100000, &maximum)) {
        out_append(out, cap, "ERR RANGE");
        return;
    }
    Item *matched[MAX_ITEMS];
    int count = 0;
    for (int i = 0; i < store->item_count; ++i) {
        Item *item = &store->items[i];
        if (only >= 0 && item->field != only) {
            continue;
        }
        if (item->quality < minimum || item->cost > maximum) {
            continue;
        }
        matched[count] = item;
        count += 1;
    }
    for (int i = 1; i < count; ++i) {
        Item *key = matched[i];
        int j = i - 1;
        while (j >= 0 && strcmp(matched[j]->id, key->id) > 0) {
            matched[j + 1] = matched[j];
            j -= 1;
        }
        matched[j + 1] = key;
    }
    out_append(out, cap, "QUERY %d", count);
    for (int i = 0; i < count; ++i) {
        Item *item = matched[i];
        out_append(out, cap, "\nITEM %s %s %d %d %d %d", item->id,
                   field_name(item->field), item->quality, item->cost,
                   item->runs, item->last);
    }
    out_append(out, cap, "\nEND");
}
