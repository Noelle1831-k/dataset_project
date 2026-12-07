#include "common.h"

void met_format_deal(const Deal *deal, char *out, size_t cap) {
    snprintf(out, cap, "DEAL id=%s rep=%s region=%s amount=%" PRId64 " units=%d status=%s",
             deal->id, deal->rep, deal->region, deal->amount, deal->units,
             dom_status_name(deal->status));
}

static void sort_amounts(int64_t *values, int count) {
    int index = 0;
    for (index = 1; index < count; index += 1) {
        int64_t key = values[index];
        int pos = index - 1;
        while (pos >= 0 && key < values[pos]) {
            values[pos + 1] = values[pos];
            pos -= 1;
        }
        values[pos + 1] = key;
    }
}

static int64_t median_of(const int64_t *ordered, int count) {
    if (count <= 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return ordered[count / 2];
    }
    return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

static int64_t percentile_of(const int64_t *ordered, int count, int pct) {
    int index = 0;
    if (count <= 0) {
        return 0;
    }
    index = ((count - 1) * pct) / 100;
    return ordered[index];
}

int met_report(const Registry *reg, char lines[][MAX_LINE], int max_lines) {
    int64_t ordered[MAX_DEALS];
    int count = 0;
    int index = 0;
    int open_count = 0;
    int closed_count = 0;
    int refunded_count = 0;
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    int64_t peak = 0;
    int64_t threshold = 0;
    int outliers = 0;
    if (max_lines < 4) {
        return 0;
    }
    open_count = reg_count_status(reg, DEAL_OPEN);
    closed_count = reg_count_status(reg, DEAL_CLOSED);
    refunded_count = reg_count_status(reg, DEAL_REFUNDED);
    for (index = 0; index < reg->count; index += 1) {
        if (reg->deals[index].status == DEAL_CLOSED) {
            ordered[count] = reg->deals[index].amount;
            count += 1;
        }
    }
    sort_amounts(ordered, count);
    if (closed_count > 0 && count > 0) {
        mean = reg_revenue(reg) / closed_count;
        median = median_of(ordered, count);
        p90 = percentile_of(ordered, count, 90);
        peak = ordered[count - 1];
        threshold = 3 * mean;
        for (index = 0; index < count; index += 1) {
            if (ordered[index] > threshold) {
                outliers += 1;
            }
        }
    }
    snprintf(lines[0], MAX_LINE, "REPORT deals=%d open=%d closed=%d refunded=%d",
             reg_size(reg), open_count, closed_count, refunded_count);
    snprintf(lines[1], MAX_LINE, "REVENUE cents=%" PRId64 " units=%" PRId64,
             reg_revenue(reg), reg_units(reg));
    snprintf(lines[2], MAX_LINE, "AMOUNT mean=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " max=%" PRId64, mean, median, p90, peak);
    snprintf(lines[3], MAX_LINE, "OUTLIERS count=%d threshold=%" PRId64, outliers, threshold);
    return 4;
}

int met_selection(const Deal *deals, int count, char lines[][MAX_LINE], int max_lines) {
    int index = 0;
    if (max_lines < 1) {
        return 0;
    }
    int produced = 0;
    snprintf(lines[0], MAX_LINE, "COUNT %d", count);
    for (index = 0; index < count && index + 1 < max_lines; index += 1) {
        met_format_deal(&deals[index], lines[index + 1], MAX_LINE);
        produced += 1;
    }
    return 1 + produced;
}

int met_leaderboard(const Row *rows, int count, char lines[][MAX_LINE], int max_lines) {
    int index = 0;
    if (max_lines < 1) {
        return 0;
    }
    snprintf(lines[0], MAX_LINE, "LEADERBOARD %d", count);
    for (index = 0; index < count && index + 1 < max_lines; index += 1) {
        snprintf(lines[index + 1], MAX_LINE, "RANK %d rep=%s revenue=%" PRId64 " deals=%d",
                 index + 1, rows[index].rep, rows[index].revenue, rows[index].deals);
    }
    return 1 + index;
}
