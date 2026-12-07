#include "app.h"

static int cmp_rank(const void *a, const void *b) {
    const Account *left = *(Account *const *)a;
    const Account *right = *(Account *const *)b;
    long long left_bps = progress_bps(left->balance, left->target);
    long long right_bps = progress_bps(right->balance, right->target);
    if (left_bps != right_bps) {
        return left_bps > right_bps ? -1 : 1;
    }
    if (left->balance != right->balance) {
        return left->balance > right->balance ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void cmd_top(Store *store, long long limit) {
    Account *rows[MAX_ACCOUNTS];
    int n = store_snapshot(store, rows);
    int take = (int)limit;
    int i = 0;
    int rank = 1;
    if (limit > n) {
        take = n;
    }
    if (n > 1) {
        qsort(rows, (size_t)n, sizeof(Account *), cmp_rank);
    }
    printf("TOPLIST %d\n", take);
    while (i < take) {
        Account *acc = rows[i];
        long long bps = progress_bps(acc->balance, acc->target);
        printf("TOP %d %s %lld %lld\n", rank, acc->id, bps, acc->balance);
        rank += 1;
        i += 1;
    }
}
