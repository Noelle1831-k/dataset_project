#include "app.h"

bool rank_less(const Job *a, const Job *b) {
    if (a->priority != b->priority) {
        return a->priority > b->priority;
    }
    if (a->bytes != b->bytes) {
        return a->bytes < b->bytes;
    }
    return strcmp(a->id, b->id) < 0;
}

static int compare_rank(const void *left, const void *right) {
    const Job *a = (const Job *)left;
    const Job *b = (const Job *)right;
    if (rank_less(a, b)) {
        return -1;
    }
    if (rank_less(b, a)) {
        return 1;
    }
    return 0;
}

int top_pending(Store *store, long long limit, Job *out, int cap) {
    int count = store_pending(store, out, cap);
    int take = count;
    qsort(out, (size_t)count, sizeof(Job), compare_rank);
    if (limit < (long long)take) {
        take = (int)limit;
    }
    return take;
}

int cmd_rank(Store *store, char **args, int nargs, const char **err) {
    static Job picked[MAX_JOBS];
    long long limit = 0;
    int count = 0;
    int index = 0;
    if (expect_args(nargs, 1, err) != 0) {
        return -1;
    }
    if (parse_int_token(args[0], 1, 50, &limit, err) != 0) {
        return -1;
    }
    count = top_pending(store, limit, picked, MAX_JOBS);
    printf("RANK %d\n", count);
    while (index < count) {
        const Job *job = &picked[index];
        printf("R %d %s %lld %lld\n", index + 1, job->id, job->priority, job->bytes);
        index += 1;
    }
    return 0;
}
