#include "app.h"

static int compare_entries(const void *left_ptr, const void *right_ptr) {
    Entry *left = *(Entry *const *)left_ptr;
    Entry *right = *(Entry *const *)right_ptr;
    if (left->score != right->score) {
        return right->score - left->score;
    }
    return left->eid - right->eid;
}

void cmd_rank(Store *store, History *history, char **tokens, int count) {
    Entry *items[MAX_ENTRIES];
    int total;
    int limit = 0;
    int shown;
    int position = 1;
    int index = 0;
    (void)history;
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_uint(tokens[1], 1, 100, &limit)) {
        printf("ERR ARG\n");
        return;
    }
    total = store_all_entries(store, items, MAX_ENTRIES);
    qsort(items, (size_t)total, sizeof(Entry *), compare_entries);
    shown = limit;
    if (shown > total) {
        shown = total;
    }
    printf("RANK %d\n", shown);
    while (index < shown) {
        printf("R %d %d %s %d %c\n", position, items[index]->eid,
               items[index]->vault, items[index]->score, items[index]->grade);
        position += 1;
        index += 1;
    }
}
