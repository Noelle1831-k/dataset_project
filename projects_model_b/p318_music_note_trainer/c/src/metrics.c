#include "common.h"

static int met_compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int64_t *met_sorted_copy(const int64_t *samples, int count, int64_t *buffer) {
    if (count <= 0) {
        return NULL;
    }
    for (int i = 0; i < count; i++) {
        buffer[i] = samples[i];
    }
    qsort(buffer, (size_t)count, sizeof(int64_t), met_compare_i64);
    return buffer;
}

int64_t met_mean(const int64_t *samples, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; i++) {
        total += samples[i];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *samples, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t buffer[REG_MAX_LAT];
    int64_t *ordered = met_sorted_copy(samples, count, buffer);
    int middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

int64_t met_p90(const int64_t *samples, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t buffer[REG_MAX_LAT];
    int64_t *ordered = met_sorted_copy(samples, count, buffer);
    int64_t index = (9 * (int64_t)count + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= (int64_t)count) {
        index = (int64_t)count - 1;
    }
    return ordered[index];
}

void met_register_line(const Exercise *ex, char *out, size_t cap) {
    snprintf(out, cap, "OK REGISTER eid=%s mode=%s level=%" PRId64 " items=%" PRId64,
             ex->id, dom_mode_label(ex->mode), ex->level, 4 + ex->level);
}

void met_answer_line(const Exercise *ex, int64_t q, int64_t expected, int64_t value,
                     int64_t hit, char *out, size_t cap) {
    snprintf(out, cap,
             "OK ANSWER eid=%s q=%" PRId64 " expected=%" PRId64 " value=%" PRId64
             " correct=%" PRId64 " accuracy_bp=%" PRId64 " streak=%" PRId64 " level=%" PRId64,
             ex->id, q, expected, value, hit,
             dom_accuracy_bp(ex->correct, ex->attempts), ex->streak, ex->level);
}

void met_inspect_line(const Exercise *ex, char *out, size_t cap) {
    snprintf(out, cap,
             "OK INSPECT eid=%s mode=%s level=%" PRId64 " seed=%" PRId64
             " attempts=%" PRId64 " correct=%" PRId64 " accuracy_bp=%" PRId64
             " streak=%" PRId64 " best_streak=%" PRId64 " latency_total=%" PRId64
             " level_ups=%" PRId64 " status=ACTIVE",
             ex->id, dom_mode_label(ex->mode), ex->level, ex->seed, ex->attempts,
             ex->correct, dom_accuracy_bp(ex->correct, ex->attempts), ex->streak,
             ex->best_streak, ex->latency_total, ex->level_ups);
}

void met_item_line(const Exercise *ex, char *out, size_t cap) {
    snprintf(out, cap,
             "ITEM eid=%s mode=%s level=%" PRId64 " attempts=%" PRId64 " accuracy_bp=%" PRId64,
             ex->id, dom_mode_label(ex->mode), ex->level, ex->attempts,
             dom_accuracy_bp(ex->correct, ex->attempts));
}

void met_rank_line(int64_t position, const RankRow *row, char *out, size_t cap) {
    snprintf(out, cap,
             "RANK pos=%" PRId64 " eid=%s value=%" PRId64 " accuracy_bp=%" PRId64
             " attempts=%" PRId64,
             position, row->eid, row->value, row->accuracy, row->attempts);
}

void met_report_line(const Registry *reg, char *out, size_t cap) {
    int64_t attempts = reg_total_attempts(reg);
    int64_t correct = reg_total_correct(reg);
    snprintf(out, cap,
             "OK REPORT exercises=%d attempts=%" PRId64 " correct=%" PRId64
             " accuracy_bp=%" PRId64 " mean_latency=%" PRId64 " median_latency=%" PRId64
             " p90_latency=%" PRId64,
             reg_count(reg), attempts, correct, dom_accuracy_bp(correct, attempts),
             met_mean(reg->latencies, reg->lat_count), met_median(reg->latencies, reg->lat_count),
             met_p90(reg->latencies, reg->lat_count));
}
