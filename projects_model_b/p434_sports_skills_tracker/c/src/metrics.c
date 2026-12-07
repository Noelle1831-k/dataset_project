#include "common.h"

typedef struct {
    int64_t mean;
    int64_t median;
    int64_t minimum;
    int64_t maximum;
} Stats;

int64_t met_mastery(const Skill *record) {
    int64_t target = record->target > 0 ? record->target : 1;
    int64_t capped = record->reps < target ? record->reps : target;
    int64_t rep_part = capped * 10000 / target;
    return record->best * 60 + rep_part * 40 / 100;
}

static int cmp_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a < b) ? -1 : (a > b) ? 1 : 0;
}

static Stats met_aggregate(const int64_t *values, size_t count) {
    Stats stats = {0, 0, 0, 0};
    if (count == 0) return stats;
    int64_t *ordered = (int64_t *)malloc(count * sizeof(int64_t));
    if (ordered == NULL) return stats;
    memcpy(ordered, values, count * sizeof(int64_t));
    qsort(ordered, count, sizeof(int64_t), cmp_values);
    int64_t total = 0;
    for (size_t i = 0; i < count; i++) total += ordered[i];
    stats.mean = total / (int64_t)count;
    if (count % 2 == 1) {
        stats.median = ordered[count / 2];
    } else {
        stats.median = (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
    }
    stats.minimum = ordered[0];
    stats.maximum = ordered[count - 1];
    free(ordered);
    return stats;
}

static void met_print_summary(const int64_t *values, size_t count) {
    Stats stats = met_aggregate(values, count);
    printf("SUMMARY mean=%" PRId64 " median=%" PRId64 " min=%" PRId64 " max=%" PRId64 "\n",
           stats.mean, stats.median, stats.minimum, stats.maximum);
}

void met_print_filter(const Skill *rows, size_t count) {
    printf("FILTER %zu\n", count);
    int64_t *values = NULL;
    if (count > 0) {
        values = (int64_t *)malloc(count * sizeof(int64_t));
        if (values == NULL) return;
    }
    for (size_t i = 0; i < count; i++) {
        int64_t score = met_mastery(&rows[i]);
        values[i] = score;
        printf("SKILL %s %s %s %" PRId64 " %" PRId64 " %" PRId64 "\n",
               rows[i].sid, rows[i].name, rows[i].sport, rows[i].level, score, rows[i].reps);
    }
    met_print_summary(values, count);
    free(values);
}

void met_print_board(const Skill *rows, size_t count) {
    printf("LEADERBOARD %zu\n", count);
    int64_t *values = NULL;
    if (count > 0) {
        values = (int64_t *)malloc(count * sizeof(int64_t));
        if (values == NULL) return;
    }
    for (size_t i = 0; i < count; i++) {
        int64_t score = met_mastery(&rows[i]);
        values[i] = score;
        printf("RANK %zu %s %" PRId64 " %" PRId64 " %" PRId64 "\n",
               i + 1, rows[i].sid, score, rows[i].best, rows[i].reps);
    }
    met_print_summary(values, count);
    free(values);
}
