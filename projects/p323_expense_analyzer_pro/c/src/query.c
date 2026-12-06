#include "app.h"

#include <stddef.h>

int sorted_items(const Store *store, int out[], int max) {
    int count = 0;
    int index = 0;
    while (index < store->item_count && count < max) {
        int position = count;
        out[count] = index;
        count += 1;
        while (position > 0) {
            const Item *left = &store->items[out[position - 1]];
            const Item *right = &store->items[out[position]];
            if (left->date < right->date) {
                break;
            }
            if (left->date == right->date && strcmp(left->id, right->id) <= 0) {
                break;
            }
            int swap = out[position - 1];
            out[position - 1] = out[position];
            out[position] = swap;
            position -= 1;
        }
        index += 1;
    }
    return count;
}

void cmd_list(const Store *store, int argc, char *argv[]) {
    const char *category = NULL;
    long long low = 0;
    long long high = 1000000000LL;
    int order[MAX_ITEMS];
    int total = 0;
    int visible = 0;
    int index = 0;
    if (argc == 1) {
        if (!valid_category(argv[0])) {
            printf("ERR CAT\n");
            return;
        }
        category = argv[0];
    } else if (argc == 3) {
        if (!valid_category(argv[0])) {
            printf("ERR CAT\n");
            return;
        }
        category = argv[0];
        if (!parse_amount(argv[1], &low)) {
            printf("ERR AMOUNT\n");
            return;
        }
        if (!parse_amount(argv[2], &high)) {
            printf("ERR AMOUNT\n");
            return;
        }
        if (low > high) {
            printf("ERR RANGE\n");
            return;
        }
    } else if (argc != 0) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    total = sorted_items(store, order, MAX_ITEMS);
    while (index < total) {
        const Item *item = &store->items[order[index]];
        if (category != NULL && strcmp(item->cat, category) != 0) {
            index += 1;
            continue;
        }
        if (item->amount < low || item->amount > high) {
            index += 1;
            continue;
        }
        visible += 1;
        index += 1;
    }
    printf("LIST %d\n", visible);
    index = 0;
    while (index < total) {
        const Item *item = &store->items[order[index]];
        if (category != NULL && strcmp(item->cat, category) != 0) {
            index += 1;
            continue;
        }
        if (item->amount < low || item->amount > high) {
            index += 1;
            continue;
        }
        printf("E %s %s %lld %lld\n", item->id, item->cat, item->amount, item->date);
        index += 1;
    }
}

int spend_by_category(const Store *store, CatTotal out[], int max) {
    int count = 0;
    int index = 0;
    while (index < store->item_count && count < max) {
        int probe = 0;
        bool found = false;
        while (probe < count) {
            if (strcmp(out[probe].cat, store->items[index].cat) == 0) {
                found = true;
                break;
            }
            probe += 1;
        }
        if (found) {
            out[probe].total += store->items[index].amount;
        } else {
            snprintf(out[count].cat, NAME_SIZE, "%s", store->items[index].cat);
            out[count].total = store->items[index].amount;
            count += 1;
        }
        index += 1;
    }
    return count;
}
