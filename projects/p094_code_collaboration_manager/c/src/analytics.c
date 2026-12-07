#include "app.h"

static int cmp_long(const void *left, const void *right)
{
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a != b) {
        return a < b ? -1 : 1;
    }
    return 0;
}

long long median_value(long long *values, int count)
{
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(long long), cmp_long);
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

static const char *busiest_dev(Store *store)
{
    Dev *best = NULL;
    int idx;
    for (idx = 0; idx < store->ndev; idx++) {
        Dev *dev = &store->devs[idx];
        if (best == NULL || dev->commits > best->commits ||
            (dev->commits == best->commits && strcmp(dev->did, best->did) < 0)) {
            best = dev;
        }
    }
    return best != NULL ? best->did : "-";
}

void handle_stats(Store *store, char **tokens, int ntok)
{
    long long sizes[MAX_FILES];
    long long total = 0;
    long long mean;
    long long changed;
    long long churn;
    int idx;
    (void)tokens;
    if (ntok != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    for (idx = 0; idx < store->nfiles; idx++) {
        sizes[idx] = store->files[idx].lines;
        total += sizes[idx];
    }
    mean = store->nfiles > 0 ? total / store->nfiles : 0;
    changed = total_changed(store);
    churn = total > 0 ? (changed * 10000) / total : 0;
    printf("STATS devs=%d files=%d commits=%lld lines=%lld mean=%lld median=%lld churn=%lld top=%s\n",
           store->ndev, store->nfiles, store->total_commits, total, mean,
           median_value(sizes, store->nfiles), churn, busiest_dev(store));
}
