#include "app.h"

/* Category scans and ranked top-K listings. */

void cmd_list(Store *store, char tokens[][TOKEN_LEN], int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *cat = tokens[1];
    if (!valid_cat(cat)) {
        printf("ERR CAT\n");
        return;
    }
    Expense ordered[MAX_ITEMS];
    int kept = 0;
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].cat, cat) == 0) {
            ordered[kept] = store->items[index];
            kept += 1;
        }
        index += 1;
    }
    sort_expenses(ordered, kept);
    printf("LIST %s %d\n", cat, kept);
    index = 0;
    while (index < kept) {
        printf("%d %lld %d\n", ordered[index].eid, ordered[index].amount, ordered[index].day);
        index += 1;
    }
}

void cmd_top(Store *store, char tokens[][TOKEN_LEN], int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!all_digits(tokens[1])) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long k = 0;
    if (!parse_uint(tokens[1], MAX_TOP, &k) || k < 1) {
        printf("ERR ARG\n");
        return;
    }
    Expense ordered[MAX_ITEMS];
    int index = 0;
    while (index < store->count) {
        ordered[index] = store->items[index];
        index += 1;
    }
    sort_expenses(ordered, store->count);
    int shown = store->count;
    if (k < (long long)shown) {
        shown = (int)k;
    }
    printf("TOP %lld %d\n", k, shown);
    index = 0;
    while (index < shown) {
        printf("%d %s %lld\n", ordered[index].eid, ordered[index].cat, ordered[index].amount);
        index += 1;
    }
}
