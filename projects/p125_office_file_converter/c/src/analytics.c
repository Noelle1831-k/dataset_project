#include "app.h"

long long mean_of(long long total, long long count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

static int compare_long(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

long long median_of(long long *values, int count) {
    int mid = 0;
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(long long), compare_long);
    mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

int cmd_stats(Store *store, char **args, int nargs, const char **err) {
    static Job done_jobs[MAX_JOBS];
    static long long qualities[MAX_JOBS];
    long long total = 0;
    long long pending = 0;
    long long done = 0;
    long long bytes_total = 0;
    long long cost_total = 0;
    long long quality_total = 0;
    long long cost_mean = 0;
    long long outliers = 0;
    int done_count = 0;
    int index = 0;
    (void)args;
    if (expect_args(nargs, 0, err) != 0) {
        return -1;
    }
    total = (long long)store->count;
    pending = (long long)count_where(store, "PENDING");
    done = total - pending;
    bytes_total = store_total_bytes(store);
    done_count = store_done(store, done_jobs, MAX_JOBS);
    while (index < done_count) {
        const Job *job = &done_jobs[index];
        cost_total += job->cost;
        quality_total += job->quality;
        qualities[index] = job->quality;
        index += 1;
    }
    cost_mean = mean_of(cost_total, done);
    index = 0;
    while (index < done_count) {
        if (done_jobs[index].cost > cost_mean * 2) {
            outliers += 1;
        }
        index += 1;
    }
    printf("STATS jobs=%lld pending=%lld done=%lld\n", total, pending, done);
    printf("BYTES total=%lld mean=%lld\n", bytes_total, mean_of(bytes_total, total));
    printf("COST total=%lld mean=%lld\n", cost_total, cost_mean);
    printf("QUALITY mean=%lld median=%lld\n", mean_of(quality_total, done),
           median_of(qualities, done_count));
    printf("OUTLIERS %lld\n", outliers);
    return 0;
}
