#include "app.h"

static int ascending_compare(const void *left, const void *right) {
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

void summarize(Store *store, StatsReport *report) {
    report->count = 0;
    report->total = 0;
    report->mean = 0;
    report->median = 0;
    report->high = 0;
    report->low = 0;
    int i = 0;
    while (i < 5) {
        report->histogram[i] = 0;
        i += 1;
    }
    if (store->count == 0) {
        return;
    }
    long long *difficulties = (long long *)malloc(store->count * sizeof(long long));
    if (difficulties == NULL) {
        return;
    }
    size_t found = 0;
    size_t index = 0;
    while (index < store->count) {
        Quest *quest = store->items[index];
        index += 1;
        if (quest->deleted) {
            continue;
        }
        long long difficulty = compute_difficulty(quest);
        difficulties[found] = difficulty;
        found += 1;
        int slot = grade_index(grade_of(difficulty));
        if (slot >= 0 && slot < 5) {
            report->histogram[slot] += 1;
        }
    }
    if (found > 1) {
        qsort(difficulties, found, sizeof(long long), ascending_compare);
    }
    report->count = (long long)found;
    long long total = 0;
    size_t j = 0;
    while (j < found) {
        total += difficulties[j];
        j += 1;
    }
    report->total = total;
    if (found > 0) {
        report->mean = total / (long long)found;
        report->median = difficulties[(found - 1) / 2];
        report->high = difficulties[found - 1];
        report->low = difficulties[0];
    }
    free(difficulties);
}

void cmd_stats(Store *store, char tokens[][MAX_TOKEN], int ntok) {
    (void)tokens;
    if (ntok != 1) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    StatsReport report;
    summarize(store, &report);
    printf("STATS %lld %lld %lld %lld %lld %lld\n", report.count, report.total, report.mean,
           report.median, report.high, report.low);
    int i = 0;
    while (i < 5) {
        printf("HIST %s %lld\n", GRADE_NAMES[i], report.histogram[i]);
        i += 1;
    }
}
