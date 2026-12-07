#include "app.h"

static int compare_rows(const void *left, const void *right) {
    const Item *a = *(const Item *const *)left;
    const Item *b = *(const Item *const *)right;
    if (a->day != b->day) {
        return a->day < b->day ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

void handle_list(Store *st, char tokens[][MAX_TOKEN], int count) {
    if (count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *cat = tokens[1];
    if (strcmp(cat, "ALL") != 0 && !valid_cat(cat)) {
        printf("ERR BAD_CAT\n");
        return;
    }
    long long low = parse_integer(tokens[2]);
    long long high = parse_integer(tokens[3]);
    if (low < 0 || high < 0 || low > high || high > MAX_MONEY) {
        printf("ERR BAD_RANGE\n");
        return;
    }
    Item *rows[MAX_ITEMS];
    int n_rows = 0;
    int pos;
    for (pos = 0; pos < st->n_items; pos += 1) {
        Item *entry = &st->items[pos];
        if (strcmp(cat, "ALL") != 0 && strcmp(entry->cat, cat) != 0) {
            continue;
        }
        if (entry->cents < low || entry->cents > high) {
            continue;
        }
        rows[n_rows] = entry;
        n_rows += 1;
    }
    qsort(rows, (size_t)n_rows, sizeof(Item *), compare_rows);
    printf("LIST %d\n", n_rows);
    for (pos = 0; pos < n_rows; pos += 1) {
        printf("%d %c %s %lld %d\n", rows[pos]->id, rows[pos]->kind, rows[pos]->cat,
               rows[pos]->cents, rows[pos]->day);
    }
}
