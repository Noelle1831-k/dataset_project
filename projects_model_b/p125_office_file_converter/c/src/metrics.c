#include "common.h"

static int value_cmp(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left, b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

int64_t met_median(int64_t *values, int count) {
    if (count == 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), value_cmp);
    if (count % 2 == 1) return values[count / 2];
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

int64_t met_percentile(int64_t *values, int count, int64_t percent) {
    if (count == 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), value_cmp);
    int64_t rank = (percent * count + 99) / 100;
    if (rank < 1) rank = 1;
    return values[rank - 1];
}

void met_record(const Record *record, char *output, size_t capacity) {
    snprintf(output, capacity, "REC id=%s kind=%s src=%s dst=%s size=%lld priority=%lld "
             "status=%s score=%lld attempts=%lld", record->id, record->kind, record->src,
             record->dst, (long long)record->size, (long long)record->priority,
             record->status, (long long)record->score, (long long)record->attempts);
}

void met_report(const Registry *registry, int journal_depth, char *output, size_t capacity) {
    Record records[MAX_RECORDS];
    int64_t sizes[MAX_RECORDS], score_values[MAX_RECORDS], size_copy[MAX_RECORDS];
    int total = reg_sorted(registry, records);
    int64_t sum = 0, score_sum = 0, max_size = 0;
    for (int index = 0; index < total; index++) {
        sizes[index] = records[index].size;
        size_copy[index] = records[index].size;
        score_values[index] = records[index].score;
        sum += records[index].size;
        score_sum += records[index].score;
        if (records[index].size > max_size) max_size = records[index].size;
    }
    int64_t median = met_median(size_copy, total);
    int64_t outliers = 0;
    if (median > 0) {
        for (int index = 0; index < total; index++) if (sizes[index] > 2 * median) outliers++;
    }
    char top_kind[TOKEN_LEN] = "none";
    int64_t top_count = 0;
    char kind_names[4][TOKEN_LEN];
    int64_t kind_counts[4];
    int kind_total = 0;
    for (int index = 0; index < total; index++) {
        int found = -1;
        for (int slot = 0; slot < kind_total; slot++) {
            if (strcmp(kind_names[slot], records[index].kind) == 0) { found = slot; break; }
        }
        if (found < 0) { found = kind_total++; strcpy(kind_names[found], records[index].kind); kind_counts[found] = 0; }
        kind_counts[found]++;
    }
    for (int slot = 0; slot < kind_total; slot++) {
        if (kind_counts[slot] > top_count ||
            (kind_counts[slot] == top_count && strcmp(kind_names[slot], top_kind) < 0)) {
            top_count = kind_counts[slot]; strcpy(top_kind, kind_names[slot]);
        }
    }
    int64_t mean = total == 0 ? 0 : sum / total;
    int64_t avg_score = total == 0 ? 0 : score_sum / total;
    snprintf(output, capacity, "METRICS total=%d queued=%lld converted=%lld failed=%lld "
             "total_kb=%lld mean_kb=%lld median_kb=%lld p90_kb=%lld max_kb=%lld "
             "avg_score=%lld outlier_kb=%lld top_kind=%s journal=%d", total,
             (long long)reg_status_count(registry, "queued"),
             (long long)reg_status_count(registry, "converted"),
             (long long)reg_status_count(registry, "failed"), (long long)sum, (long long)mean,
             (long long)median, (long long)met_percentile(sizes, total, 90),
             (long long)max_size, (long long)avg_score, (long long)outliers, top_kind,
             journal_depth);
}
