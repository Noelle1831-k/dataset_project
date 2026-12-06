#include "app.h"

static bool record_matches(const Record *rec, int cat, int lo, int hi) {
    if (cat >= 0 && category_index(rec->cat) != cat) {
        return false;
    }
    if (rec->level < lo) {
        return false;
    }
    if (rec->level > hi) {
        return false;
    }
    return true;
}

int select_count(Store *store, int cat, int lo, int hi) {
    int total = 0;
    int i = 0;
    while (i < store->count) {
        if (record_matches(store->items[i], cat, lo, hi)) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

void do_list(Store *store, char (*args)[TOKEN_MAX], int nargs) {
    if (nargs != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    int cat = -1;
    if (strcmp(args[0], "*") != 0) {
        cat = category_index(args[0]);
        if (cat < 0) {
            printf("ERR CAT\n");
            return;
        }
    }
    int lo = 0;
    if (!parse_int_token(args[1], &lo)) {
        printf("ERR ARG\n");
        return;
    }
    int hi = 0;
    if (!parse_int_token(args[2], &hi)) {
        printf("ERR ARG\n");
        return;
    }
    printf("CNT %d\n", select_count(store, cat, lo, hi));
    int index = 0;
    while (index < store->count) {
        const Record *rec = store->items[index];
        if (record_matches(rec, cat, lo, hi)) {
            print_record(rec);
        }
        index += 1;
    }
}
