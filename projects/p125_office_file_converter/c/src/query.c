#include "app.h"

int sort_by_id(const void *left, const void *right) {
    const Job *a = (const Job *)left;
    const Job *b = (const Job *)right;
    return strcmp(a->id, b->id);
}

int cmd_list(Store *store, char **args, int nargs, const char **err) {
    static Job picked[MAX_JOBS];
    char scope[8];
    int count = 0;
    int index = 0;
    if (expect_args(nargs, 1, err) != 0) {
        return -1;
    }
    to_upper_copy(args[0], scope, sizeof(scope));
    if (strcmp(scope, "ALL") != 0) {
        if (parse_format(args[0], scope, err) != 0) {
            return -1;
        }
    }
    while (index < MAX_JOBS) {
        Job *job = &store->jobs[index];
        if (job->used && (strcmp(scope, "ALL") == 0 || strcmp(job->dst, scope) == 0)) {
            picked[count] = *job;
            count += 1;
        }
        index += 1;
    }
    qsort(picked, (size_t)count, sizeof(Job), sort_by_id);
    printf("LIST %d\n", count);
    index = 0;
    while (index < count) {
        const Job *job = &picked[index];
        printf("JOB %s %s %s %s %lld %lld\n", job->id, job->src, job->dst, job->status,
               job->priority, job->bytes);
        index += 1;
    }
    return 0;
}
