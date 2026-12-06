#include "app.h"

long long integer_mean(long long total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / (long long)count;
}

int lower_median(const int *amounts, int count) {
    if (count <= 0) {
        return 0;
    }
    return amounts[(count - 1) / 2];
}

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

Stats compute_stats(Store *store, const char *region) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    int amounts[MAX_RECORDS];
    char reps[MAX_RECORDS][NAME_LEN];
    int rep_count = 0;
    for (int i = 0; i < store->size; i += 1) {
        Record *rec = &store->items[i];
        if (region != NULL && strcmp(rec->region, region) != 0) {
            continue;
        }
        stats.count += 1;
        stats.total += (long long)rec->amount;
        stats.units += (long long)rec->units;
        amounts[stats.count - 1] = rec->amount;
        int found = 0;
        for (int j = 0; j < rep_count; j += 1) {
            if (strcmp(reps[j], rec->rep) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            snprintf(reps[rep_count], NAME_LEN, "%s", rec->rep);
            rep_count += 1;
        }
        if (stats.count == 1 || rec->amount > stats.max_value) {
            stats.max_value = rec->amount;
        }
        if (stats.count == 1 || rec->amount < stats.min_value) {
            stats.min_value = rec->amount;
        }
    }
    qsort(amounts, (size_t)stats.count, sizeof(int), compare_ints);
    stats.median = lower_median(amounts, stats.count);
    stats.mean = integer_mean(stats.total, stats.count);
    stats.reps = rep_count;
    return stats;
}

void cmd_stats(Store *store, int argc, char *argv[]) {
    need_range(argc, 1, 2);
    const char *region = NULL;
    if (argc == 2) {
        region = parse_region(argv[1]);
    }
    Stats stats = compute_stats(store, region);
    printf("STATS %d total=%lld mean=%lld median=%d max=%d min=%d units=%lld reps=%d\n",
           stats.count, stats.total, stats.mean, stats.median,
           stats.max_value, stats.min_value, stats.units, stats.reps);
}
