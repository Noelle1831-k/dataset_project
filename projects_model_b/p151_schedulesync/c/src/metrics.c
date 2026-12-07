#include "common.h"

static int duration_compare(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    return (first > second) - (first < second);
}

int64_t met_basis_points(int64_t numerator, int64_t denominator) {
    if (denominator <= 0) {
        return 0;
    }
    return numerator * 10000 / denominator;
}

int met_percentile_index(int total, int percent) {
    if (total <= 0) {
        return 0;
    }
    int index = (percent * total + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= total) {
        index = total - 1;
    }
    return index;
}

static int report_window(const Pairs *pairs, const char *key, int64_t fallback,
                         int64_t *out) {
    const char *text = lex_pair_get(pairs, key);
    if (text == NULL) {
        *out = fallback;
        return 1;
    }
    int64_t value = 0;
    if (!lex_parse_uint(text, &value)) {
        printf("ERR FORMAT\n");
        return 0;
    }
    if (value < 0 || value > MAX_START) {
        printf("ERR RANGE\n");
        return 0;
    }
    *out = value;
    return 1;
}

void met_run_report(const Task *tasks, int count, const Pairs *pairs) {
    for (int index = 0; index < pairs->count; index++) {
        if (strcmp(pairs->items[index].key, "from") != 0 &&
            strcmp(pairs->items[index].key, "to") != 0) {
            printf("ERR ARG\n");
            return;
        }
    }
    int64_t low = 0;
    int64_t high = 0;
    if (!report_window(pairs, "from", 0, &low) ||
        !report_window(pairs, "to", MAX_START, &high)) {
        return;
    }
    if (low > high) {
        printf("ERR RANGE\n");
        return;
    }
    int durations[MAX_TASKS];
    int selected = 0;
    int planned = 0;
    int done = 0;
    int skipped = 0;
    int64_t minutes = 0;
    int64_t total_priority = 0;
    for (int index = 0; index < count; index++) {
        const Task *task = &tasks[index];
        if (task->start < low || task->start > high) {
            continue;
        }
        selected++;
        durations[selected - 1] = task->duration;
        total_priority += task->priority;
        if (task->status == TS_DONE) {
            done++;
        } else if (task->status == TS_SKIPPED) {
            skipped++;
        } else {
            planned++;
            minutes += task->duration;
        }
    }
    qsort(durations, (size_t)selected, sizeof(int), duration_compare);
    int median = 0;
    int p90 = 0;
    if (selected > 0) {
        median = durations[(selected - 1) / 2];
        p90 = durations[met_percentile_index(selected, 90)];
    }
    int64_t average = met_basis_points(total_priority, selected);
    int64_t completion = met_basis_points(done, done + skipped);
    int64_t load = met_basis_points(minutes, high - low + 1);
    if (load > 10000) {
        load = 10000;
    }
    printf("REPORT count=%d planned=%d done=%d skipped=%d "
           "minutes=%" PRId64 " avg_priority_bps=%" PRId64 " "
           "median_duration=%d p90_duration=%d completion_bps=%" PRId64
           " load_bps=%" PRId64 "\n",
           selected, planned, done, skipped, minutes, average, median, p90,
           completion, load);
}
