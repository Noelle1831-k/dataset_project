#include "common.h"

static int cmp_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

void met_err_bad_arg(const char *field) {
    printf("ERR BAD_ARG %s\n", field);
}

void met_err_dup_id(const char *id) {
    printf("ERR DUP_ID %s\n", id);
}

void met_err_no_id(const char *id) {
    printf("ERR NO_ID %s\n", id);
}

void met_err_unknown(const char *head) {
    printf("ERR UNKNOWN_CMD %s\n", head);
}

void met_err_syntax(const char *usage) {
    printf("ERR SYNTAX %s\n", usage);
}

int64_t met_floor_bps(int64_t spent, int64_t limit) {
    if (limit <= 0) {
        return 0;
    }
    return (spent * FULL_BPS) / limit;
}

int64_t met_median(int64_t *values, size_t n) {
    if (n == 0) {
        return 0;
    }
    qsort(values, n, sizeof(int64_t), cmp_i64);
    if (n % 2 == 1) {
        return values[n / 2];
    }
    return (values[n / 2 - 1] + values[n / 2]) / 2;
}

int64_t met_percentile90(int64_t *values, size_t n) {
    size_t rank;
    if (n == 0) {
        return 0;
    }
    qsort(values, n, sizeof(int64_t), cmp_i64);
    rank = (90 * n + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > n) {
        rank = n;
    }
    return values[rank - 1];
}

void met_report(const Registry *reg, int64_t alerts) {
    int64_t values[MAX_ENVELOPES];
    Envelope leaders[MAX_ENVELOPES];
    int64_t limit = reg_total_limit(reg);
    int64_t spent = reg_total_spent(reg);
    int64_t total = 0;
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    int64_t max_value = 0;
    int64_t min_value = 0;
    size_t n = reg_count(reg);
    size_t index;
    size_t k;
    if (n > 0) {
        for (index = 0; index < n; index += 1) {
            total += reg->items[index].spent;
        }
        reg_spent_values(reg, values);
        mean = total / (int64_t)n;
        median = met_median(values, n);
        p90 = met_percentile90(values, n);
        max_value = values[n - 1];
        min_value = values[0];
    }
    printf("SUMMARY envelopes=%zu limit=%" PRId64 " spent=%" PRId64 " remaining=%" PRId64
           " util=%" PRId64 " over=%zu near=%zu alerts=%" PRId64 "\n",
           n, limit, spent, limit - spent, met_floor_bps(spent, limit),
           srch_count_over(reg->items, n), reg_count_status(reg, "NEAR"), alerts);
    printf("STATS mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64 " max=%" PRId64
           " min=%" PRId64 "\n",
           mean, median, p90, max_value, min_value);
    k = srch_topk(reg->items, n, TOP_SIZE, leaders, MAX_ENVELOPES);
    if (k == 0) {
        printf("TOP k=0\n");
    } else {
        for (index = 0; index < k; index += 1) {
            printf("TOP k=%zu id=%s util=%" PRId64 " spent=%" PRId64 "\n", index + 1,
                   leaders[index].id, dom_util_bps(&leaders[index]), leaders[index].spent);
        }
    }
}
