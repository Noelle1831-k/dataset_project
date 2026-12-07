#include "app.h"

static int rank_before(const Task *left, const Task *right) {
    if (left->elapsed != right->elapsed) {
        return left->elapsed > right->elapsed;
    }
    return left->tid < right->tid;
}

static void sort_rank(Task **items, int size) {
    for (int index = 1; index < size; index += 1) {
        Task *key = items[index];
        int slot = index - 1;
        while (slot >= 0 && !rank_before(items[slot], key)) {
            items[slot + 1] = items[slot];
            slot -= 1;
        }
        items[slot + 1] = key;
    }
}

int cmd_rank(Store *store, char tokens[][TOKEN_LEN], int count) {
    if (count != 2) {
        printf("ERR ARGS\n");
        return 0;
    }
    long long limit = 0;
    const char *error = NULL;
    if (!parse_range(tokens[1], 0, MAX_TS, &limit, &error)) {
        printf("%s\n", error);
        return 0;
    }
    Task *items[MAX_TASKS];
    int size = 0;
    for (int index = 0; index < store->count; index += 1) {
        items[size] = &store->items[index];
        size += 1;
    }
    sort_rank(items, size);
    int printed = 0;
    while (printed < size && (long long)printed < limit) {
        printf("R %d %d %lld\n", printed + 1, items[printed]->tid,
               items[printed]->elapsed);
        printed += 1;
    }
    printf("END %d\n", printed);
    return 1;
}
