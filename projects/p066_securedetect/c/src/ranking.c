#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Alert *a = (const Alert *)left;
    const Alert *b = (const Alert *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->aid, b->aid);
}

void apply_top(Store *store, char **args, int argc) {
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int limit = 0;
    if (!parse_int(args[0], &limit)) {
        printf("ERR ARG\n");
        return;
    }
    if (limit < 1 || limit > 1000) {
        printf("ERR RANGE\n");
        return;
    }
    Alert pool[STORE_CAPACITY];
    int total = store_active(store, pool);
    qsort(pool, (size_t)total, sizeof(Alert), compare_rank);
    if (limit > total) {
        limit = total;
    }
    printf("TOP %d\n", limit);
    int rank = 0;
    while (rank < limit) {
        printf("RANK %d %s %d\n", rank + 1, pool[rank].aid, pool[rank].score);
        rank += 1;
    }
}
