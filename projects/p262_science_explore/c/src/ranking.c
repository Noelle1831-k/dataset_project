#include "app.h"

static int comes_before(const Item *left, const Item *right) {
    int left_score = left->quality * 100 - left->cost;
    int right_score = right->quality * 100 - right->cost;
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left->cost != right->cost) {
        return left->cost < right->cost;
    }
    return strcmp(left->id, right->id) < 0;
}

void cmd_rank(Store *store, int argc, char **argv, char *out, size_t cap) {
    if (argc != 2) {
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
    int limit = 0;
    if (!parse_bounded(argv[1], 1, 100, &limit)) {
        out_append(out, cap, "ERR RANGE");
        return;
    }
    Item *chosen[MAX_ITEMS];
    int count = 0;
    for (int i = 0; i < store->item_count; ++i) {
        Item *item = &store->items[i];
        if (only >= 0 && item->field != only) {
            continue;
        }
        chosen[count] = item;
        count += 1;
    }
    for (int i = 1; i < count; ++i) {
        Item *key = chosen[i];
        int j = i - 1;
        while (j >= 0 && comes_before(key, chosen[j])) {
            chosen[j + 1] = chosen[j];
            j -= 1;
        }
        chosen[j + 1] = key;
    }
    int shown = count < limit ? count : limit;
    out_append(out, cap, "RANK %d", shown);
    for (int i = 0; i < shown; ++i) {
        Item *item = chosen[i];
        int score = item->quality * 100 - item->cost;
        out_append(out, cap, "\nTOP %d %s %d", i + 1, item->id, score);
    }
    out_append(out, cap, "\nEND");
}
