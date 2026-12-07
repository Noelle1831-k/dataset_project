#include "app.h"

int puzzle_metric(const Puzzle *puzzle) {
    int denom = puzzle->difficulty + puzzle->hints * 10 + 1;
    return (puzzle->reward * 1000) / denom;
}

static int compare_rank(const void *leftPtr, const void *rightPtr) {
    const Puzzle *left = *(const Puzzle *const *)leftPtr;
    const Puzzle *right = *(const Puzzle *const *)rightPtr;
    int leftMetric = puzzle_metric(left);
    int rightMetric = puzzle_metric(right);
    if (leftMetric != rightMetric) {
        return leftMetric > rightMetric ? -1 : 1;
    }
    if (left->difficulty != right->difficulty) {
        return left->difficulty < right->difficulty ? -1 : 1;
    }
    if (left->pid != right->pid) {
        return left->pid < right->pid ? -1 : 1;
    }
    return 0;
}

void do_rank(Store *store, char **tok, int ntok) {
    static const Puzzle *pool[MAX_PUZZLES];
    int limit = 0;
    int count = 0;
    int i;
    int shown = 0;
    if (!store->ready) {
        printf("ERR INIT\n");
        return;
    }
    if (!tok_arity(tok, ntok, 2)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int_range(tok[1], 1, 20, &limit)) {
        printf("ERR ARG\n");
        return;
    }
    for (i = 0; i < store->count; i += 1) {
        if (store->items[i].solved == 0) {
            pool[count] = &store->items[i];
            count += 1;
        }
    }
    qsort(pool, (size_t)count, sizeof(pool[0]), compare_rank);
    for (i = 0; i < count; i += 1) {
        if (shown >= limit) {
            break;
        }
        shown += 1;
        printf("RANK %d %d %d\n", shown, pool[i]->pid, puzzle_metric(pool[i]));
    }
    printf("END %d\n", shown);
}
